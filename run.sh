#!/usr/bin/env bash
set -euo pipefail
editor_root=$(cd -- "$(dirname -- "$0")" && pwd -P)
editor_build="${JSD_EDITOR_BUILD_DIR:-$editor_root/build}"
if [[ ! -x "$editor_build/jsd-editor" ]]; then "$editor_root/build.sh"; fi
exec "$editor_build/jsd-editor" "$@"
