#!/bin/bash
# Signs the built AU + VST3, wraps them in a signed installer, and notarizes it.
# Used by the GitHub workflow. Needs: KEYCHAIN, APPLE_ID, APPLE_APP_PASSWORD, APPLE_TEAM_ID.
set -euo pipefail

VERSION="$1"
ART="build/JerryTron_artefacts/Release"
COMPONENT="$(find "$ART/AU" -maxdepth 1 -name '*.component' | head -1)"
VST3="$(find "$ART/VST3" -maxdepth 1 -name '*.vst3' | head -1)"
NAME="$(basename "$COMPONENT" .component)"
SAFE_NAME="${NAME// /-}"

# 1) Sign the plug-ins (hardened runtime + timestamp are required for notarization)
for BUNDLE in "$COMPONENT" "$VST3"; do
    codesign --force --options runtime --timestamp --keychain "$KEYCHAIN" \
             --sign "Developer ID Application" "$BUNDLE"
    codesign --verify --strict --verbose=2 "$BUNDLE"
done

# 2) Lay out the files where they'll be installed
ROOT="$(mktemp -d)"
mkdir -p "$ROOT/Library/Audio/Plug-Ins/Components" "$ROOT/Library/Audio/Plug-Ins/VST3"
cp -R "$COMPONENT" "$ROOT/Library/Audio/Plug-Ins/Components/"
cp -R "$VST3"      "$ROOT/Library/Audio/Plug-Ins/VST3/"

# Stop the installer from "relocating" the plug-ins to some other copy it finds
pkgbuild --analyze --root "$ROOT" components.plist
python3 - <<'EOF'
import plistlib
with open("components.plist", "rb") as f: items = plistlib.load(f)
for item in items: item["BundleIsRelocatable"] = False
with open("components.plist", "wb") as f: plistlib.dump(items, f)
EOF

# 3) Build the signed installer
mkdir -p dist
PKG="dist/${SAFE_NAME}-${VERSION}-Mac.pkg"
pkgbuild --root "$ROOT" --component-plist components.plist \
         --identifier "com.personalplugins.jerrytron.pkg" --version "$VERSION" \
         --install-location "/" \
         --sign "Developer ID Installer" --keychain "$KEYCHAIN" --timestamp \
         "$PKG"

# 4) Notarize with Apple and attach the approval ticket
xcrun notarytool submit "$PKG" --apple-id "$APPLE_ID" --password "$APPLE_APP_PASSWORD" \
      --team-id "$APPLE_TEAM_ID" --wait
xcrun stapler staple "$PKG"
spctl --assess --type install --verbose "$PKG"
echo "Done: $PKG"
