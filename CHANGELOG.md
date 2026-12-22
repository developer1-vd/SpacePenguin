# Changelog

What changed in each SpacePenguin release, newest first. Security fixes are
marked **Security**; see [SECURITY.md](SECURITY.md) for which releases get them.
The format follows [Keep a Changelog](https://keepachangelog.com/), and versions
follow [Semantic Versioning](https://semver.org/).

## [Unreleased]

### Changed

- Android: the app ID is now `io.github.developer1_vd.spacepenguin` (it was `org.spacepenguin.browser`, under a domain the project does not own). Android treats it as a new app: it installs beside 1.0.0 instead of updating it. Uninstall the old one; its bookmarks and settings do not carry over.

## [1.0.0] - 2026-12-21

The first stable release. It is 1.0.0-rc.8 with the change below; the release candidates list everything that came before.

### Changed

- SpacePenguin's own pages share one plain design: about: pages, the new-tab page, about:logins, the store, and the pages shown when a site is blocked, needs HTTPS or crashes. They use the same colours (and your chosen accent), one system font, 6–8px corners and labelled fields, in light and dark; pill-shaped buttons, oversized corners and the floating card around about: pages are gone. The website follows the same colours, with new screenshots.

## [1.0.0-rc.8] - 2026-11-27

### Security

- The AppImage, Windows, macOS, Android and iOS builds now use Qt 6.11.3, whose web engine is Chromium 140 with its security fixes. They were on Qt 6.8.3, with Chromium 122 from early 2024. The Flatpak and Linux distribution packages already used their own newer Qt.

### Changed

- macOS 13 Ventura or newer and iOS 17 or newer are needed, as Qt 6.11 needs; macOS 12 Monterey and iOS 16 stay on 1.0.0-rc.7.

### Fixed

- Turning blocking off for a site now lets through everything its pages load. It used to cover only requests to the site's own address, so a shop's images and scripts from its other domains (ebaystatic.com for eBay) were still blocked, and turning it off didn't fix a broken page.
- Linux packages: release candidates now have the version `1.0.0~rc.N` in the .deb and .rpm (it was `1.0.0` for every one), so apt and dnf update from one to the next and to 1.0.0.
- Linux packages: each .deb and .rpm is named after the distribution it was built for (`spacepenguin-1.0.0-rc.8-debian13-amd64.deb`), so a release keeps all of them. Debian's and Ubuntu's .deb (and Fedora's and openSUSE's .rpm) had the same name, and a release kept only one: rc.7's .rpm is openSUSE's, which does not install on Fedora.
- The .deb could carry stray bytes after its contents, which dpkg ignores but apt's own reader refuses (`apt install ./file.deb` on some systems, and package repositories). It is now rewritten with dpkg-deb.

## [1.0.0-rc.7] - 2026-11-24

### Added

- A setup wizard on a new install's first start: the search engine, light or dark and the colour, privacy (ad blocking, HTTPS-only, tracking in links, sponsor segments, saving logins), what SpacePenguin is for, and bookmarks from another browser. Existing installs never see it.
- Apps open from links: "Open in app" buttons, Roblox's *Play*, and sign-in pages that send you back to an app (Discord, Zoom, Teams, Slack, Spotify, VS Code, mailto: and others) now open the app, after a bar asks; *Always Open* remembers the site and app (not in private or Tor windows). Links that run programs or open local files are never opened.
- Roblox on Linux: when nothing on the computer opens Roblox's links, SpacePenguin points to Sober on Flathub.
- Flatpak apps install from the browser: a .flatpakref downloaded from Flathub's Install button is offered for installing right away, for your user only, so no password is needed. Inside the Flatpak, your software centre installs it.

## [1.0.0-rc.6] - 2026-11-23

### Fixed

- Picture-in-Picture started from Ctrl+Alt+P or the menu showed the whole page in its small window instead of the video: Chromium allows a video to go full screen only just after a click in the page. The video now fills the window either way.

### Added

- A 40-second trailer on the website, with music written for it (`tools/trailer/music.py`).

## [1.0.0-rc.5] - 2026-11-20

### Fixed

- Closing SpacePenguin could still crash it (SIGSEGV) after regular, not private, windows, as seen in the Flatpak: the browser profiles were deleted only with the application, after Chromium had shut down. They now go first.

## [1.0.0-rc.4] - 2026-11-17

### Added

- End-to-end encryption for classes: what teacher and students send each other (blocked sites, reasons, names, requests) is encrypted with the key from the class code before it is signed, so others on the school network see none of it. Teacher and students need this version, or a newer one, to share a class.
- AES-256 encryption: Settings › Privacy & Security can export your saved logins and settings (bookmarks included) as an encrypted backup (AES-256-GCM, with a key from PBKDF2-SHA256 at 600,000 rounds) and restore one on another computer. The work is done by Chromium's WebCrypto, so SpacePenguin carries no cryptography of its own.
- A primary password for saved logins: once set, they cannot be seen, filled in or exported until it is given, once per start. Only a PBKDF2 verifier of it is kept.
- A VPN switch in the toolbar: everything SpacePenguin loads, its own updates and filter lists included, goes through Tor (free, no account) or through a SOCKS5 or HTTP server of your VPN service or your own (Settings › Privacy & Security). Names are resolved by the proxy and WebRTC cannot go around it. If the VPN cannot start, SpacePenguin connects to nothing until you choose. Changing it restarts SpacePenguin with the same tabs.
- A translator: Translate Page (Ctrl+Shift+Y, View menu) and Translate Selection (right-click), with Google Translate, Bing Translator, DeepL, Yandex Translate or a LibreTranslate server of your choosing, which translates the page in place. SpacePenguin offers to translate pages that are not in your languages (Settings › General turns that off). Nothing is sent until you ask; LibreTranslate is not used from Tor windows, where it would not go through Tor.
- Languages in Settings › General: SpacePenguin's own language (and so how dates and numbers are written), the languages websites are asked for, in order (Accept-Language and navigator.languages), and the spelling dictionaries, instead of only the system's. Any language and region can be added.
- Read Aloud (text to speech): View › Read Aloud or Ctrl+Alt+S reads the selected text, or else the page's article, in the page's language, with the system's own voices: macOS speech, Windows speech, or speech-dispatcher or eSpeak on Linux. Nothing leaves the computer. Right-click selected text to read just that; the speed is in Settings › General. The text reaches the speech program on its standard input, never on its command line, where other users of the computer could see it.
- Picture-in-Picture: a page's video plays in a small window that stays over the others (View › Picture-in-Picture, Ctrl+Alt+P, or right-click a video). The tab keeps its place and the video keeps playing; Escape, closing the window or *Bring It Back* returns it.
- Mouse gestures: hold the right mouse button and draw on a page. ← back, → forward, ↑ to the top, ↓ to the bottom, ↑↓ reload, ↓← new tab, ↓→ close tab, ↑← reopen the closed tab. A right click without drawing still opens the menu. Settings › General turns them off.
- A Homebrew cask for macOS (`brew install --cask spacepenguin` from the SpacePenguin tap) and winget manifests for Windows, both written for each release by `tools/update-package-manifests.sh`.

### Fixed

- SpacePenguin could crash on the way out: a window that was still open, or only scheduled to close, could keep its pages past the browser profile they belong to. All windows now go before the profile.
- On Linux, playing a video (YouTube, or a tab reopened at start-up) could still close the browser, Gamer mode or not: Chromium handed decoded frames to QtWebEngine in a form it cannot take on Linux. Videos are now decoded without the GPU on Linux.

## [1.0.0-rc.3] - 2026-11-16

The third release candidate for 1.0.

### Added

- Yandex, Amazon and eBay as search engines, in Settings › General and the menu's Search With.

### Changed

- The new-tab button sits right after the last tab instead of at the far end of the tab row.

### Fixed

- Videos (YouTube and others) no longer crash the browser on Linux with Gamer mode's GPU boost on: it no longer turns on zero-copy there, which Chromium cannot do on Linux.
- The ad blocker could block the page you opened, such as a DuckDuckGo search, which then showed ERR_ACCESS_DENIED. It misread which kind of request each one was, so rules meant for scripts or images could match the page itself. Now a page is only blocked by a rule for the whole site or one marked $document.
- The AppImage could crash the first time it checked a site's certificate on distributions with a different NSS version than the build machine, such as Fedora. It now uses the system's NSS instead of bundling part of it.
- The Linux install script installed 0.1-A instead of the newest release candidate, and then failed to add the menu entry. It now installs the newest release, release candidates included, and finds the menu entry under either app name.

## [1.0.0-rc.2] - 2026-11-15

The second release candidate for 1.0.

### Added
- **Printing**: Print… (Ctrl+P) and Save Page as PDF…, in the menu and the File menu.
- **HTTPS-only mode** (Settings › Privacy & Security, off by default): plain http
  sites are loaded over https, with a warning before one that has no secure
  version. Addresses on your own computer or network are left alone.
- **Spell checking** in text boxes, in your own languages, with suggestions on
  right-click. The AppImage now carries English dictionaries.
- **Screen reader names** for every button and list, so screen readers no longer
  announce icon buttons as just "button".
- **Translations**: SpacePenguin can now be translated; see CONTRIBUTING.md.
- A version number in the settings, so later releases can change how settings are
  stored without breaking existing profiles.

### Fixed
- Messages with a count read correctly in English ("1 bookmark", not "1 bookmark(s)").
- Starting SpacePenguin with an address no longer leaves an empty tab beside it.
- History no longer counts each restored tab as a new visit on every start.
- Duplicate opens the copy next to the original, in its tab group, with its history.
- The website's Windows and macOS download rows are laid out properly again.

## [1.0.0-rc.1] - 2026-11-15

The first release candidate for 1.0.

### Added
- Saved logins kept in the system's keyring: the Secret Service on Linux and
  the BSDs, and the macOS Keychain.
- A Flatpak for x86-64 and ARM64, and SpacePenguin's own Flatpak repository,
  so `flatpak update` keeps it current.
- Classroom mode's messages between the teacher's and students' browsers are
  signed with the class code, and a recorded one cannot be replayed.
- SECURITY.md, explaining how to report a vulnerability.

### Fixed
- Typing an address with a port and a path (`localhost:3000/app`) opens it
  instead of a blank page; local addresses open over http.
- No crash when quitting with Quit.

### Security
- Websites can no longer show SpacePenguin's own pages, saved logins among them,
  in a frame.
- The store's settings can only be changed by the store page itself.
- A login is saved and filled in only for the site it belongs to.
- Only a class's blocked page can ask the teacher to unblock a site.

## [0.1-A] - 2026-11-01

The first public build: ad and tracker blocking (YouTube's too), SponsorBlock,
private and Tor windows, side tabs and tab groups, reader view, user scripts and
their store, sites installed as apps, saved logins (about:logins), crash
recovery, roles for developers, gamers, students, workers and teachers, and
packages for Windows, macOS, Linux, the BSDs, Chromebooks, Android and iPhone.

[Unreleased]: https://github.com/developer1-vd/SpacePenguin/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/developer1-vd/SpacePenguin/compare/v1.0.0-rc.8...v1.0.0
[1.0.0-rc.8]: https://github.com/developer1-vd/SpacePenguin/compare/v1.0.0-rc.7...v1.0.0-rc.8
[1.0.0-rc.7]: https://github.com/developer1-vd/SpacePenguin/compare/v1.0.0-rc.6...v1.0.0-rc.7
[1.0.0-rc.6]: https://github.com/developer1-vd/SpacePenguin/compare/v1.0.0-rc.5...v1.0.0-rc.6
[1.0.0-rc.5]: https://github.com/developer1-vd/SpacePenguin/compare/v1.0.0-rc.4...v1.0.0-rc.5
[1.0.0-rc.4]: https://github.com/developer1-vd/SpacePenguin/compare/v1.0.0-rc.3...v1.0.0-rc.4
[1.0.0-rc.3]: https://github.com/developer1-vd/SpacePenguin/compare/v1.0.0-rc.2...v1.0.0-rc.3
[1.0.0-rc.2]: https://github.com/developer1-vd/SpacePenguin/compare/v1.0.0-rc.1...v1.0.0-rc.2
[1.0.0-rc.1]: https://github.com/developer1-vd/SpacePenguin/compare/v0.1-A...v1.0.0-rc.1
[0.1-A]: https://github.com/developer1-vd/SpacePenguin/releases/tag/v0.1-A
