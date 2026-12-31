#!/bin/bash
#
# Build and run the desktop version of Maziak, on Linux.
#
# Usage, from any folder:
#
#   ./docs/scripts/build_and_run.sh
#
# Arguments are given to the game, for example, to measure its speed:
#
#   ./docs/scripts/build_and_run.sh --profile
#
# This needs some packages, see https://richelbilderbeek.github.io/maziak/build/
# If SFML 3 is not installed, it is built once, into the folder 'sfml' of the
# repository. To use an SFML 3 at another place, set SFML_DIR to its folder
#
set -euo pipefail

root_folder=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
build_folder=$root_folder/build/release

for program in qmake6 make g++ cmake git; do
  if ! command -v "$program" > /dev/null; then
    echo "Error: the program '$program' is not installed." >&2
    echo "See https://richelbilderbeek.github.io/maziak/build/ for what to install" >&2
    exit 1
  fi
done

# Is SFML 3 installed at one of the default places?
is_sfml_3_installed() {
  local file
  for file in /usr/local/include/SFML/Config.hpp /usr/include/SFML/Config.hpp; do
    if [ -f "$file" ]; then
      # Only the first one found is used by the compiler
      grep -qE "define SFML_VERSION_MAJOR +3" "$file"
      return
    fi
  done
  return 1
}

if [ -z "${SFML_DIR:-}" ] && ! is_sfml_3_installed; then
  export SFML_DIR=$root_folder/sfml
  # The SFML configuration file is only there after a complete installation
  if [ ! -f "$SFML_DIR/lib/cmake/SFML/SFMLConfig.cmake" ]; then
    echo "Building SFML 3. This takes some minutes and is only done once"
    "$root_folder/scripts/install_sfml.sh" "$SFML_DIR"
  fi
fi

echo "Building Maziak"
mkdir -p "$build_folder"
cd "$build_folder"
qmake6 "$root_folder/MaziakDesktopSfml.pro" > /dev/null
make --silent "-j$(nproc)" release

echo "Running Maziak"
cd "$root_folder"
exec "$build_folder/MaziakDesktopSfml" "$@"
