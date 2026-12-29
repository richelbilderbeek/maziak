#!/bin/bash
#
# Build all programs, run these and all tests, and measure the code coverage.
# Fails if a test fails or if the code coverage is below 100%.
#
# Usage, from the root folder of the repository:
#
#   ./scripts/measure_coverage.sh
#
# Needs: qmake6, SFML 3 (see scripts/install_sfml.sh), Boost, gcovr, xvfb and xdotool
#
set -euo pipefail

if [ ! -f MaziakConsole.pro ]; then
  echo "Run this script from the root folder of the repository"
  exit 1
fi

root_folder=$PWD
build_folder=$root_folder/build/coverage
rm -rf "$build_folder"

# There is no sound card needed: a silent one is used
export ALSA_CONFIG_PATH=$root_folder/scripts/silent_sound_card.conf

# There is no screen needed: everything is shown on a virtual one
if [ -z "${MAZIAK_HAS_VIRTUAL_SCREEN:-}" ]; then
  export MAZIAK_HAS_VIRTUAL_SCREEN=1
  exec xvfb-run -a -s "-screen 0 1280x800x24" "$0" "$@"
fi

for project in \
  MaziakConsole MaziakConsoleTest \
  MaziakDesktopQt MaziakDesktopQtTest \
  MaziakDesktopSfml MaziakDesktopSfmlTest
do
  echo "Building $project"
  mkdir -p "$build_folder/$project"
  cd "$build_folder/$project"
  qmake6 "CONFIG+=debug" "QMAKE_CXXFLAGS+=--coverage" "QMAKE_LFLAGS+=--coverage" "$root_folder/$project.pro" > /dev/null
  make --silent "-j$(nproc)" debug > build.log 2>&1 || { cat build.log; exit 1; }
done
cd "$root_folder"

# Click on 'Quit' in the menu of a program that has its window in the middle
# of the screen or at its top left, then wait until the program ends
click_quit() {
  local process_id=$1
  sleep 3
  local window_id
  window_id=$(xdotool search --onlyvisible --name '^Maziak' | tail -1)
  xdotool mousemove --window "$window_id" 326 630
  sleep 0.5
  xdotool click 1
  timeout 20 tail --pid="$process_id" -f /dev/null
  wait "$process_id"
}

echo "Testing the game logic"
"$build_folder/MaziakConsoleTest/MaziakConsoleTest"

echo "Testing the desktop version, which uses SFML"
"$build_folder/MaziakDesktopSfmlTest/MaziakDesktopSfmlTest"

echo "Testing the browser version, which uses Qt"
QT_QPA_PLATFORM=offscreen "$build_folder/MaziakDesktopQtTest/MaziakDesktopQtTest"

echo "Running the console version"
echo q | "$build_folder/MaziakConsole/MaziakConsole" > /dev/null

echo "Running the desktop version"
"$build_folder/MaziakDesktopSfml/MaziakDesktopSfml" &
click_quit $!
"$build_folder/MaziakDesktopSfml/MaziakDesktopSfml" --profile

echo "Running the desktop version without its resources, which must fail"
lonely_folder=$(mktemp -d)
cp "$build_folder/MaziakDesktopSfml/MaziakDesktopSfml" "$lonely_folder"
if (cd "$lonely_folder" && ./MaziakDesktopSfml); then
  echo "The program should have failed"
  exit 1
fi
rm -r "$lonely_folder"

echo "Running the browser version"
QT_QPA_PLATFORM=xcb "$build_folder/MaziakDesktopQt/MaziakDesktopQt" &
click_quit $!
QT_QPA_PLATFORM=offscreen "$build_folder/MaziakDesktopQt/MaziakDesktopQt" --profile

echo "Measuring the code coverage"
gcovr --root . "$build_folder" \
  --exclude '.*_test\.(cpp|h)' --exclude '.*moc_.*' --exclude '.*qrc_.*' \
  --exclude '.*ui_.*' --exclude '.*\.moc' \
  --exclude-noncode-lines --merge-mode-functions=separate \
  --print-summary --txt --xml coverage.xml --fail-under-line 100
