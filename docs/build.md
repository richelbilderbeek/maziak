# Build and run

To only play the game, there is no need to build it:
[play it in your browser](play.md)
or [download it for Linux or Windows](https://github.com/richelbilderbeek/maziak/releases).

## Desktop version

These are the steps to build and run the game
on Ubuntu 24.04 and similar Linux systems.

Install the needed packages:

```bash
sudo apt install git g++ make cmake qmake6 qt6-base-dev libgl1-mesa-dev \
  libx11-dev libxrandr-dev libxi-dev libxcursor-dev libudev-dev
```

Download the code:

```bash
git clone https://github.com/richelbilderbeek/maziak
cd maziak
```

Build and run the game, using
[the script `docs/scripts/build_and_run.sh`](https://github.com/richelbilderbeek/maziak/blob/main/docs/scripts/build_and_run.sh):

```bash
./docs/scripts/build_and_run.sh
```

The first time, this takes some minutes, as it also builds SFML 3
if that is not installed.

## Console version

The console version does not need SFML:

```bash
mkdir -p build/console
cd build/console
qmake6 ../../MaziakConsole.pro
make release
./MaziakConsole
```

## Windows and browser version

These versions are built by continuous integration scripts,
that show all steps:

- [Build on Windows](https://github.com/richelbilderbeek/maziak/blob/main/.github/workflows/build_windows.yaml)
- [Build for the browser](https://github.com/richelbilderbeek/maziak/blob/main/.github/workflows/build_wasm.yaml)
