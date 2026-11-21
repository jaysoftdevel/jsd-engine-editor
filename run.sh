#!/usr/bin/env bash
set -euo pipefail
editor_root=$(cd -- "$(dirname -- "$0")" && pwd -P)
editor_build="${JSD_EDITOR_BUILD_DIR:-$editor_root/build}"
"$editor_root/build.sh" "${JSD_BUILD_TYPE:-Release}"
exec "$editor_build/jsd-editor" "$@"
