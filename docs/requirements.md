<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Maziak.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in [`docs/requirements.md`](https://github.com/richelbilderbeek/maziak/blob/main/docs/requirements.md), in a table for each section | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L218) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L230) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L240) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L249) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L268) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L283) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L292) |
| R1.2.1 | Each requirement that is done is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L302) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L318) |
| R1.4 | When a requirement mentions another section, such as [the maze screen](#11-maze-screen), [the menu](#9-menu-screen) or [the console version](#13-console-version), it links to that section | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L345) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Maziak is a simple retro maze game, that is a port of the MSX and Sinclair ZX Spectrum game Maziak/Maziacs/Mazogs | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L382) |
| R2.2 | The goal of the player is to find the exit of the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L388), [2](pics/InstructionScreen.png) |
| R2.3 | The player wins the game when reaching the exit | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L396) |
| R2.4 | The game is over when the player fights an enemy without having a sword | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L405), [2](pics/InstructionScreen.png) |
| R2.5 | Nothing happens anymore in the maze after the game is won or over | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L417) |

## 3. Maze

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | A maze consists of walls, roads, one start, one exit, swords, prisoners, enemies and a treasure chest | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L428) |
| R3.2 | A maze is generated randomly. The same random seed gives the same maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L444) |
| R3.3 | A maze can be rectangular ([issue #4](https://github.com/richelbilderbeek/maziak/issues/4)). In every maze, the exit can be reached from every road | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L451) |
| R3.4 | The width and height of a maze are at least 7, and are 3 more than a multiple of 4, such as 7, 11, 15 and 19 | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L464) |
| R3.5 | Outside of the maze, there are only walls | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L473) |
| R3.6 | The start, exit, swords, prisoners, enemies and treasure chest are placed at dead ends | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L481) |
| R3.7 | The start is not too close to the exit: the distance between these, in a straight line, is more than 40% of the height of the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L492) |
| R3.8 | Of the dead ends without the start and exit, one third has a sword, one tenth has a prisoner and one quarter has an enemy, rounded down. If there is a dead end left, one has a treasure chest | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L504) |
| R3.9 | Each game has a new maze, also when playing the same difficulty again | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L390) |

## 4. Player

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The player starts at the start of the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L520) |
| R4.2 | The player starts with a sword | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L526) |
| R4.3 | The player can walk up, down, left and right, one square at a time | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L532) |
| R4.4 | The player cannot walk through walls, nor out of the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L554) |
| R4.5 | The player is animated when walking. When not walking, the player stands still, looking in the direction last chosen | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L562) |
| R4.6 | The player looks different with and without a sword | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L584) |

## 5. Swords

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The player takes a sword by walking onto it, after which the sword is gone from the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L593) |
| R5.2 | The player can carry one sword: a player that has a sword cannot walk onto another one | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L606) |
| R5.3 | A sword defeats one enemy, after which the sword is gone | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L615), [2](pics/InstructionScreen.png) |

## 6. Enemies and fights

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | Enemies near the player walk towards the player, over empty squares. All other enemies stand still | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L624) |
| R6.2 | Enemies are animated | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L655) |
| R6.3 | A fight starts when the player walks onto an enemy, after which the enemy is gone from the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L663) |
| R6.4 | A player that has a sword wins the fight and the game continues | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L674), [2](pics/InstructionScreen.png) |
| R6.5 | A fight is animated, differently for a player with and without a sword | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L683) |
| R6.6 | The player cannot walk during a fight | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L694) |
| R6.7 | The game plays fitting sound effects when the main character fights an enemy, matching the animation | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L753) |
| R6.8 | The player must be unable to pass an enemy without an encounter, i.e. the player cannot run through an enemy | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L705) |

## 7. Prisoners

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A prisoner shows the way to the exit when the player walks onto it, after which the prisoner is gone from the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L754) |
| R7.2 | The way to the exit is shown temporarily: 5 seconds for the desktop and browser version and 20 turns for [the console version](#13-console-version) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L766) |
| R7.3 | The way to the exit starts at the square where the player freed the prisoner | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L786) |
| R7.4 | While the way to the exit is shown, the player cannot walk onto another prisoner. After that, the player can | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L796) |
| R7.5 | Prisoners are animated, at another pace than the enemies ([issue #14](https://github.com/richelbilderbeek/maziak/issues/14), [issue #20](https://github.com/richelbilderbeek/maziak/issues/20)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L805) |
| R7.6 | When the main character moves over the yellow road, the background behind the character must show so (i.e. it must be yellow, not white) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L785), [2](screenshots/GameMaziakYellowRoad_3_8.png) |

## 8. Difficulty

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There are three difficulties: easy, medium and hard | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L401) |
| R8.2 | The higher the difficulty, the bigger the maze ([issue #10](https://github.com/richelbilderbeek/maziak/issues/10)): 19 x 19 squares for easy, 499 x 499 squares for medium and 999 x 999 squares for hard | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L416) |
| R8.3 | The game starts with the difficulty set to easy | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L424) |

## 9. Menu screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R9.1 | The menu shows the three difficulties, start, instructions, about and quit | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L430), [2](screenshots/GameMaziakMenu_3_8.png) |
| R9.2 | The selected difficulty has another color than the others | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L446), [2](screenshots/GameMaziakMenu_3_8.png) |
| R9.3 | The up and down arrow keys select an easier and harder difficulty | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L460) |
| R9.4 | `S` starts the game, `I` shows [the instructions](#10-instructions-and-about-screen), `A` shows [the about screen](#10-instructions-and-about-screen), `Q` and `Escape` quit | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L470) |
| R9.5 | Each item in the menu can be clicked with the mouse | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L492) |
| R9.6 | The menu shows a player and a fight, that look more dangerous at a higher difficulty | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L517) |
| R9.7 | The menu, [instructions and about screen](#10-instructions-and-about-screen) have a maze as background | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L535), [2](screenshots/GameMaziakMenu_3_8.png) |
| R9.8 | After [the instructions, the about screen](#10-instructions-and-about-screen) ([issue #7](https://github.com/richelbilderbeek/maziak/issues/7)) and a game, the menu is shown again | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L550) |

## 10. Instructions and about screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R10.1 | The instructions show the player, exit, enemy, sword and prisoner, with what these do, and what happens when these meet | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L566), [2](pics/InstructionScreen.png) |
| R10.2 | The about screen shows the version, the copyright, where to download the game and the license | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L816) |
| R10.3 | The 'About screen' shows the URL of the Zensical page of the game. Clicking on it takes the user to this page | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L848), [2](screenshots/GameMaziakAbout_3_8.png) |

## 11. Maze screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R11.1 | In the desktop version, the maze is shown full screen | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L577) |
| R11.2 | The player sees 11 x 11 squares of the maze, with the player in the center | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L586), [2](screenshots/GameMaziak_3_8.png) |
| R11.3 | In the desktop and browser version, the player walks with the arrow keys and goes back to [the menu](#9-menu-screen) with `Escape` | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L606) |
| R11.4 | The game is drawn 60 times per second | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L624) |
| R11.5 | The game goes at a speed that a human can follow | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L826) |
| R11.6 | There is a tile with a treasure chest ([issue #19](https://github.com/richelbilderbeek/maziak/issues/19)). The player takes it by walking onto it, after which it is gone from the maze. Taking it has no other effect, similar to the game that Maziak is based on | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L842), [2](screenshots/GameMaziakTreasure_3_8.png) |

## 12. End of game screens

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R12.1 | The game over screen shows the text 'Game over' and a tombstone | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L637) |
| R12.2 | The game won screen shows the text 'Congratulations' and a cheering player ([issue #9](https://github.com/richelbilderbeek/maziak/issues/9)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L651) |
| R12.3 | The cheering player is animated | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L665) |
| R12.4 | Both screens can be closed with any key or mouse click, after 2.5 seconds | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L675) |
| R12.5 | Both screens scale the pictures in a blocky, retro way | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L693) |
| R12.6 | The 'Game Won' screen plays a happy song in the theme of the game | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L822) |
| R12.7 | The 'Game Over' screen plays a sad song in the theme of the game | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L835) |

## 13. Console version

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R13.1 | The game can be played in a console, with the maze drawn as text | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L855) |
| R13.2 | The keys are `w` (up), `a` (left), `s` (down), `d` (right) and `q` (quit), followed by enter. Any other key waits | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L862) |
| R13.3 | Pressing only enter shows the keys | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L882) |
| R13.4 | At the end of the game, it shows 'You won the game' or 'GAME OVER' | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L893) |
| R13.5 | The command-line arguments `--about`, `--help`, `--history` and `--version` show information about the game | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L908) |

## 14. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R14.1 | The code is at <https://github.com/richelbilderbeek/maziak> | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L917) |
| R14.2 | Written in a modern version of C++ ([issue #23](https://github.com/richelbilderbeek/maziak/issues/23)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L923) |
| R14.3 | The game logic is separate from the user interface | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L929) |
| R14.4 | The desktop version uses a modern version of SFML. The browser version uses a modern version of Qt ([issue #17](https://github.com/richelbilderbeek/maziak/issues/17), [issue #23](https://github.com/richelbilderbeek/maziak/issues/23)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L941) |
| R14.5 | The code compiles without warnings | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L950) |
| R14.6 | The speed of the desktop version can be measured with the command-line argument `--profile`, which shows the biggest maze for 10 seconds | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L706) |
| R14.7 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L960) |
| R14.8 | Maziak has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L967) |
| R14.9 | The root `README.md` gives the commands to build and run the game | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L989) |
| R14.10 | There is a script `docs/scripts/build_and_run.sh` that builds and runs the game | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L997) |

## 15. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R15.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1007) |
| R15.2 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1014) |
| R15.3 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/maziak) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1020) |
| R15.4 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1026) |
| R15.5 | A new release is created when a version tag is pushed, with the desktop version for Linux and Windows and the browser version. A CI script checks that the game has the same version as the tag | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1034) |

## 16. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R16.1 | A CI script checks that the game builds and that its tests pass, for the game logic, the desktop version and the browser version | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1044) |
| R16.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1055) |
| R16.3 | A CI script checks that the browser version starts, by starting a game in a browser | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1061) |
| R16.4 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1067) |
| R16.5 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1073) |
| R16.6 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1079) |
| R16.7 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1085) |

## 17. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R17.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1092) |
| R17.2 | The 'Play' page has the game, playable in the browser, and tells which keys to use | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1098) |
| R17.3 | The 'Screenshots' page has screenshots of the game, of the current and older versions | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1105) |
| R17.4 | The 'History' page has the history of the game and links to the original game | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1112) |
| R17.5 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1119) |
| R17.6 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1133) |
| R17.7 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme ([issue #21](https://github.com/richelbilderbeek/maziak/issues/21)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1140) |
| R17.8 | The website must have a logo, that is the main character ([issue #22](https://github.com/richelbilderbeek/maziak/issues/22)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1159), [2](pics/Logo.png) |
| R17.9 | The screenshots at the website, except for the historic ones at the 'Screenshots' page, are of the current version of the game ([issue #22](https://github.com/richelbilderbeek/maziak/issues/22)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1166) |
| R17.10 | The website describes how to build and run the game | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/requirements_test.cpp#L1195) |
| R17.11 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/maziak/issues/24) |

## 18. Music and sound

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R18.1 | The game plays a music song at [the main menu](#9-menu-screen) that fits the game and context ([issue #21](https://github.com/richelbilderbeek/maziak/issues/21)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L715) |
| R18.2 | The game plays a music song in the game that fits the game and context ([issue #21](https://github.com/richelbilderbeek/maziak/issues/21)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L724) |
| R18.3 | `M` turns the music and sound effects off and on | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L735) |
| R18.4 | The game plays a different in-game music per [difficulty](#8-difficulty) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/sfmlmaziakapp_test.cpp#L884) |

<!-- markdownlint-enable MD013 -->
