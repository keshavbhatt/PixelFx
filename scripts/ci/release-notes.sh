#!/usr/bin/env bash
# Prints the notes of a GitHub release: the version's section of CHANGELOG.md, then how to install
# or update PixelFx on each channel (packaging/release-install.md).
#   scripts/ci/release-notes.sh 2.0.5
set -euo pipefail
version="$1"
cd "$(dirname "$0")/../.."
notes=$(awk -v v="$version" 'index($0, "## [" v "] - ") == 1 {on = 1; next} on && /^## \[/ {exit} on' CHANGELOG.md)
[ -n "$notes" ] || { echo "CHANGELOG.md has no dated section for $version" >&2; exit 1; }
printf '%s\n\n' "$notes"
sed "s/\${VERSION}/$version/g" packaging/release-install.md
