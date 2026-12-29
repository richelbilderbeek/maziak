#!/bin/bash
#
# Download, build and install SFML 3, at a fixed commit.
#
# Usage, from the root folder of the repository:
#
#   # Install to /usr/local
#   ./scripts/install_sfml.sh
#
#   # Install to another folder
#   ./scripts/install_sfml.sh ~/sfml
#
# On Ubuntu, this needs:
#
#   sudo apt-get install cmake git libx11-dev libxrandr-dev libxi-dev \
#     libxcursor-dev libudev-dev libgl1-mesa-dev
#
set -euo pipefail

version=3.1.0
commit=8835b6b955c96fa1ad1278a8dae6f05c4143effc
install_folder=${1:-/usr/local}
source_folder=$(mktemp -d)

git -C "$source_folder" init --quiet
git -C "$source_folder" fetch --quiet --depth 1 https://github.com/SFML/SFML.git "$commit"
git -C "$source_folder" checkout --quiet FETCH_HEAD
echo "Building SFML $version"

if [ "${OS:-}" == "Windows_NT" ]; then
  generator="MinGW Makefiles"
else
  generator="Unix Makefiles"
fi

cmake -S "$source_folder" -B "$source_folder/build" -G "$generator" \
  -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DSFML_BUILD_NETWORK=OFF \
  -DSFML_USE_SYSTEM_DEPS=OFF \
  -DCMAKE_INSTALL_PREFIX="$install_folder" > /dev/null
cmake --build "$source_folder/build" --parallel 4 > /dev/null

if [ -w "$install_folder" ] || mkdir -p "$install_folder" 2> /dev/null && [ -w "$install_folder" ]; then
  cmake --install "$source_folder/build" > /dev/null
else
  sudo cmake --install "$source_folder/build" > /dev/null
fi
if [ "$(uname)" == "Linux" ] && [ "$install_folder" == "/usr/local" ]; then
  sudo ldconfig 2> /dev/null || ldconfig
fi
rm -rf "$source_folder"
echo "Installed SFML $version to $install_folder"
