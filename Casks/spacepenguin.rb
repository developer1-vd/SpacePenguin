# Install with:
#   brew tap developer1-vd/spacepenguin
#   brew trust developer1-vd/spacepenguin
#   brew install --cask spacepenguin
# Written by tools/update-package-manifests.sh in developer1-vd/SpacePenguin;
# copied here for each release.
cask "spacepenguin" do
  version "1.0.0"
  sha256 "6ff39ea6a3022fcd781e7c531deaf5954a5cd8dca10093e0ffded8c6d74e69c6"

  url "https://github.com/developer1-vd/SpacePenguin/releases/download/v#{version}/SpacePenguin-#{version}-macos.dmg"
  name "SpacePenguin"
  desc "Secure, lightweight browser built on Qt and Chromium"
  homepage "https://github.com/developer1-vd/SpacePenguin"

  # Release candidates count too: GitHub marks them pre-releases, which livecheck
  # skips by default.
  livecheck do
    url :url
    regex(/^v?(\d+(?:\.\d+)+(?:-rc\.\d+)?)$/i)
    strategy :github_releases do |json, regex|
      json.map do |release|
        next if release["draft"]

        match = release["tag_name"]&.match(regex)
        next if match.blank?

        match[1]
      end
    end
  end

  depends_on macos: :ventura

  app "SpacePenguin.app"

  zap trash: [
    "~/Library/Application Support/SpacePenguin",
    "~/Library/Caches/SpacePenguin",
    "~/Library/Preferences/invalid.spacepenguin.SpacePenguin.plist",
    "~/Library/Saved Application State/org.spacepenguin.SpacePenguin.savedState",
  ]

  caveats <<~EOS
    SpacePenguin is not notarised by Apple yet, so macOS stops the first start.
    Open it once, then go to System Settings > Privacy & Security and click
    "Open Anyway".
  EOS
end
