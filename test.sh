#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
./build.sh "${JSD_BUILD_TYPE:-release}" -DJSD_EDITOR_TESTS=ON "$@"
editor_cmake="${CMAKE:-cmake}"
editor_build="${JSD_EDITOR_BUILD_DIR:-$PWD/build}"
"$editor_cmake" --build "$editor_build" --target jsd-editor-tests
editor_ctest="${CTEST:-ctest}"
if [[ "$editor_cmake" == */* && -x "$(dirname -- "$editor_cmake")/ctest" ]]; then editor_ctest="$(dirname -- "$editor_cmake")/ctest"; fi
"$editor_ctest" --test-dir "$editor_build" --output-on-failure
