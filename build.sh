#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
editor_root=$(pwd -P)
if [[ "${1:-}" == clean ]]; then
    rm -rf -- "$editor_root/build" "$editor_root/bin" "$editor_root/lib" "$editor_root/lib64" "$editor_root/share"
    rm -rf -- "$editor_root/include/jsd" "$editor_root/include/frontier" "$editor_root/include/frontier-compat" "$editor_root/include/Jolt" "$editor_root/include/SDL2"
    printf 'Removed editor build and generated SDK outputs. Sources and projects were kept.\n'
    exit 0
fi
mode="${1:-release}"
case "$mode" in release|Release) build_type=Release;; debug|Debug) build_type=Debug;; *) printf 'Usage: ./build.sh [release|debug|clean] [CMake options...]\n' >&2; exit 2;; esac
if [[ $# -gt 0 ]]; then shift; fi
editor_cmake="${CMAKE:-cmake}"
if ! command -v "$editor_cmake" >/dev/null 2>&1; then printf 'CMake 3.20+ is required. See README.md.\n' >&2; exit 2; fi
editor_build="${JSD_EDITOR_BUILD_DIR:-$editor_root/build}"
"$editor_cmake" -S "$editor_root" -B "$editor_build" -DCMAKE_BUILD_TYPE="$build_type" -DJSD_HEADLESS_ONLY="${JSD_HEADLESS_ONLY:-OFF}" -DCMAKE_INSTALL_PREFIX="$editor_root" -DCMAKE_INSTALL_LIBDIR=lib "$@"
"$editor_cmake" --build "$editor_build" --parallel "${JSD_BUILD_JOBS:-4}"
printf 'Built %s/jsd-editor\n' "$editor_build"
