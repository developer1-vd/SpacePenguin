#!/usr/bin/env python3
"""Imports a private-key secret into gpg (the GnuPG home in $GNUPGHOME).

    read-key.py <environment variable> [what to paste, for the errors]

Reads the secret from the environment variable named by the first argument and
hands the key to gpg --import on its standard input: it is never printed or
written to a file, so no log or leftover file can hold it. Pastes into GitHub's secret box get mangled in a few
usual ways, and this undoes them: the line breaks turned into spaces or lost,
Windows line endings, quotes around it, or the whole file base64-encoded.

When it is not a private key it says what it is instead, as a GitHub error, and
never prints any of the secret.
"""
import base64
import binascii
import os
import re
import subprocess
import sys

BEGIN = "-----BEGIN PGP PRIVATE KEY BLOCK-----"
END = "-----END PGP PRIVATE KEY BLOCK-----"


# Dashes and spaces that phones and "smart punctuation" put in place of the
# armour's "-----" and plain spaces.
DASHES = re.compile("[\u2010-\u2015\u2212\ufe58\ufe63\uff0d]")
SPACES = re.compile("[\u00a0\u2000-\u200b\u202f\u205f\u3000\ufeff]")
ARMOUR = re.compile(r"-+\s*(BEGIN|END) PGP PRIVATE KEY BLOCK\s*-+")

SECRET = ""
NAME = sys.argv[1]
SOURCE = sys.argv[2] if len(sys.argv) > 2 else f"{NAME}.txt"


def describe(secret):
    """What the secret looks like, without any of its contents."""
    odd = sorted({f"U+{ord(c):04X}" for c in secret if ord(c) > 126 or (ord(c) < 32 and c not in "\r\n\t")})
    return (f"it is {len(secret)} characters on {secret.count(chr(10)) + 1} lines"
            f"{', has a BEGIN' if 'BEGIN' in secret else ', no BEGIN'}"
            f"{', has an END' if 'END' in secret else ', no END'}"
            f"{', unusual characters ' + ' '.join(odd[:8]) if odd else ''}")


def fail(message):
    if SECRET:
        sizes = {"REPO_GPG_PRIVATE_KEY": "56", "FLATPAK_GPG_PRIVATE_KEY": "55"}
        hint = f"; {NAME}.txt is about 3,400 characters on {sizes[NAME]} lines" if NAME in sizes else ""
        message += f" ({describe(SECRET)}{hint})"
    print(f"::error::{message}", file=sys.stderr)
    sys.exit(1)


def rewrap(text):
    """The armour between BEGIN and END, rebuilt with proper line breaks."""
    body = text.split(BEGIN, 1)[1].split(END, 1)[0]
    # Drop armour headers such as "Comment: ..." (they hold a colon and a space).
    lines = [l for l in re.split(r"[\r\n]+", body) if not re.match(r"^\s*[A-Za-z-]+: ", l)]
    data = re.sub(r"\s+", "", "".join(lines))
    checksum = ""
    match = re.search(r"=([A-Za-z0-9+/]{4})$", data)
    if match and len(data) % 4 == 1:  # "=XXXX" after the base64 is the checksum
        checksum, data = "=" + match.group(1), data[: match.start()]
    if not re.fullmatch(r"[A-Za-z0-9+/]+={0,2}", data):
        fail(f"{NAME} has characters a key cannot hold between its BEGIN "
             f"and END lines: paste {SOURCE} again, unchanged.")
    try:
        base64.b64decode(data, validate=True)
    except binascii.Error:
        fail(f"{NAME} is cut short: paste the whole of {SOURCE}, "
             "BEGIN and END lines included.")
    wrapped = "\n".join(data[i:i + 64] for i in range(0, len(data), 64))
    return f"{BEGIN}\n\n{wrapped}\n{checksum + chr(10) if checksum else ''}{END}\n"


def main():
    global SECRET
    SECRET = os.environ.get(sys.argv[1], "")
    secret = SPACES.sub(" ", DASHES.sub("-", SECRET)).strip().strip("\"'\u201c\u201d\u2018\u2019").strip()
    # Put the armour lines back to five dashes each, whatever the paste made of them.
    secret = ARMOUR.sub(lambda m: f"-----{m.group(1)} PGP PRIVATE KEY BLOCK-----", secret)
    if not secret:
        fail(f"Set the {NAME} secret (Settings › Secrets and variables › Actions).")
    if BEGIN not in secret:
        try:
            decoded = base64.b64decode(re.sub(r"\s+", "", secret), validate=True).decode()
        except (binascii.Error, UnicodeDecodeError):
            decoded = ""
        if BEGIN in decoded:
            secret = decoded  # saved base64-encoded; that works too
        elif "BEGIN PGP" not in secret and "END PGP" not in secret and re.fullmatch(r"[A-Za-z0-9+/=\s]{100,}", secret):
            # Only the key's text, its BEGIN and END lines left out of the paste: put them back.
            # gpg still checks it, so text that isn't the key is refused there.
            secret = f"{BEGIN}\n\n{secret}\n{END}"
        elif "BEGIN PGP PUBLIC KEY BLOCK" in secret:
            fail(f"{NAME} holds the public key; it needs the private key ({SOURCE}).")
        elif "BEGIN PGP SIGNATURE" in secret or "revocation" in secret.lower():
            fail(f"{NAME} holds a signature or revocation certificate; it needs the private key "
                 f"({SOURCE}).")
        else:
            fail(f"{NAME} is not a private key (no BEGIN PGP PRIVATE KEY BLOCK line): paste the "
                 f"whole of {SOURCE}, BEGIN and END lines included.")
    if END not in secret:
        fail(f"{NAME} is cut short (no END PGP PRIVATE KEY BLOCK line): paste the whole of "
             f"{SOURCE}.")
    if secret.count(BEGIN) > 1:
        fail(f"{NAME} holds more than one key: paste only {SOURCE}.")
    imported = subprocess.run(["gpg", "--batch", "--quiet", "--import"], input=rewrap(secret).encode(),
                              stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, check=False)
    if imported.returncode != 0:
        fail(f"gpg could not read {NAME}: paste the whole of {SOURCE} again.")


main()
