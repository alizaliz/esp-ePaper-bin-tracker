#!/usr/bin/env bash
# Provisions a board with the default profile: release firmware with no Wi-Fi,
# address or location, and nothing saved in flash. It shows the setup screen,
# a QR code for the config page, until it's set up there.
#
#   tools/provision.sh <xiao|waveshare> [git ref]
#
# waveshare is the deprecated prototyping board.
#
# Builds the ref (default: the latest release tag) in a temporary worktree,
# which has no src/config.h, so the firmware matches what CI publishes. Then
# erases the whole flash (saved settings, schedule and battery log) and
# uploads. Set PORT to choose the serial port. Run from the repo root, with
# PlatformIO installed.
set -euo pipefail

case "${1:-}" in
  xiao) ENV=xiao-esp32c6 ;;
  waveshare) ENV=esp32-c6-devkitc-1 ;;
  *) sed -n '2,14p' "$0" | sed 's/^# \{0,1\}//'; exit 1 ;;
esac
REF="${2:-$(git describe --tags --abbrev=0)}"
UPLOAD_PORT=()
if [ -n "${PORT:-}" ]; then UPLOAD_PORT=(--upload-port "$PORT"); fi

REPO="$(pwd)"
WORK="$(mktemp -d)/bin-tracker"
cleanup() { git -C "$REPO" worktree remove --force "$WORK" 2>/dev/null || true; }
trap cleanup EXIT

echo "Building $REF for $ENV with the default profile..."
git worktree add --quiet --detach "$WORK" "$REF"
cd "$WORK"
[ ! -e src/config.h ] || { echo "src/config.h is in the worktree; stopping" >&2; exit 1; }
# The first build after a fresh checkout can fail once while PlatformIO sets
# up the ESP-IDF component manager; a second run succeeds (as in CI).
pio run -e "$ENV" >/dev/null 2>&1 || pio run -e "$ENV" >/dev/null

VERSION="$(git describe --tags --always)"
grep -q -a "$VERSION" ".pio/build/$ENV/firmware.bin" || { echo "Built firmware isn't $VERSION; stopping" >&2; exit 1; }
echo "Built $VERSION."

# Runs a PlatformIO target, showing the whole log only if it fails.
run() {
  local log="$WORK/pio.log"
  if ! pio run -e "$ENV" -t "$1" ${UPLOAD_PORT[@]+"${UPLOAD_PORT[@]}"} >"$log" 2>&1; then
    cat "$log" >&2
    echo "$1 failed. If the board is asleep, press its button and try again." >&2
    exit 1
  fi
}
echo "Erasing the flash..."
run erase
echo "Uploading..."
run upload
echo "Provisioned $VERSION. The board shows the setup screen until it's set up on the config page."
