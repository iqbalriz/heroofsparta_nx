#!/bin/sh
# Build heroofsparta_nx.nro (the launcher) with the runtime's launcher build
# (devkitPro's 64-bit toolchain container). Build the wrapper first
# (../build.sh): the NRO carries ../heroofsparta_nx.nsp and ../heroofsparta_nx.build.
HERE="$(cd "$(dirname "$0")" && pwd)"
LAUNCHER_DIR="$HERE" PAYLOAD=heroofsparta_nx exec "$HERE/../runtime/launcher/build.sh" "$@"
