#!/usr/bin/env bash
# The web version as one program per OS, no install and no network (web/portable): the site from
# scripts/build-web.sh (build/web/site) goes inside it. Needs Go. -> build/portable/
#   scripts/build-portable.sh            # Windows x64 (kepyur-portable.exe) and arm64, Linux, macOS
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
SITE=$ROOT/build/web/site
OUT=$ROOT/build/portable
[ -f "$SITE/index.html" ] || { echo "no $SITE: run scripts/build-web.sh first" >&2; exit 1; }
rm -rf "$ROOT/web/portable/site" "$OUT"
cp -r "$SITE" "$ROOT/web/portable/site"
mkdir -p "$OUT"
cd "$ROOT/web/portable"
build() { CGO_ENABLED=0 GOOS=$1 GOARCH=$2 go build -trimpath -ldflags="-s -w" -o "$OUT/$3" .; }
build windows amd64 kepyur-portable.exe
build windows arm64 kepyur-portable-arm64.exe
build linux amd64 kepyur-portable-linux
build darwin arm64 kepyur-portable-macos
rm -rf "$ROOT/web/portable/site"
ls -la "$OUT"
