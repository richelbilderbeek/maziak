#!/bin/bash
#
# Create the screenshots of the current version of the game, for the website.
# These have the version in their name, such as GameMaziak_3_8.png
#
# Usage, from the root folder of the repository:
#
#   ./scripts/create_screenshots.sh
#
# Needs the same programs as scripts/measure_coverage.sh
#
set -euo pipefail

version=$(grep -oP 'return "\K[0-9]+\.[0-9]+(?=")' maziakmenudialog.cpp | tr . _)
root_folder=$PWD
build_folder=$(mktemp -d)
picture_folder=$(mktemp -d)

cd "$build_folder"
qmake6 "$root_folder/MaziakDesktopSfmlTest.pro" > /dev/null
make --silent "-j$(nproc)" debug > /dev/null
cd "$root_folder"
export ALSA_CONFIG_PATH=$root_folder/scripts/silent_sound_card.conf
MAZIAK_SCREENSHOTS=$picture_folder xvfb-run -a -s "-screen 0 1280x800x24" \
  "$build_folder/MaziakDesktopSfmlTest" > /dev/null 2>&1

cp "$picture_folder/maze.png" "docs/screenshots/GameMaziak_$version.png"
cp "$picture_folder/menu_easy.png" "docs/screenshots/GameMaziakMenu_$version.png"
cp "$picture_folder/instructions.png" "docs/screenshots/GameMaziakInstructions_$version.png"
cp "$picture_folder/solution.png" "docs/screenshots/GameMaziakSolution_$version.png"
cp "$picture_folder/treasure.png" "docs/screenshots/GameMaziakTreasure_$version.png"
cp "$picture_folder/yellow_road.png" "docs/screenshots/GameMaziakYellowRoad_$version.png"
cp "$picture_folder/about.png" "docs/screenshots/GameMaziakAbout_$version.png"
rm -r "$build_folder" "$picture_folder"
echo "Created the screenshots of version ${version/_/.}"
