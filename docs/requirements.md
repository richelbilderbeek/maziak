<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Maziak,
as collected from its code, its website and its GitHub issues.

The status of a requirement is 'Done' or 'To do'.
Its proof links to where the requirement was found or is fulfilled,
such as the code, a test or a page of this website.

## R1. Requirements

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | These requirements are acted upon | Done | [1](https://github.com/richelbilderbeek/maziak/commit/b12765aaff1840b9781cab4815c1536608fa387e) |

## R2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Maziak is a simple retro maze game, that is a port of the MSX and Sinclair ZX Spectrum game Maziak/Maziacs/Mazogs | Done | [1](README.md), [2](history.md) |
| R2.2 | The goal of the player is to find the exit of the maze | Done | [1](history.md), [2](pics/InstructionScreen.png) |
| R2.3 | The player wins the game when reaching the exit | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L111), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.cpp#L372) |
| R2.4 | The game is over when the player fights an enemy without having a sword | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakterminal_test.cpp#L84), [2](pics/InstructionScreen.png) |
| R2.5 | Nothing happens anymore in the maze after the game is won or over | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L106), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L117) |

## R3. Maze

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | A maze consists of walls, roads, one start, one exit, swords, prisoners, enemies and a treasure chest | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmaze_test.cpp#L68), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L296) |
| R3.2 | A maze is generated randomly. The same random seed gives the same maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakintgrid.cpp#L12), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakintmaze_test.cpp#L57) |
| R3.3 | A maze can be rectangular ([issue #4](https://github.com/richelbilderbeek/maziak/issues/4)). In every maze, the exit can be reached from every road | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakintmaze_test.cpp#L49), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L308) |
| R3.4 | The width and height of a maze are at least 7, and are 3 more than a multiple of 4, such as 7, 11, 15 and 19 | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakintgrid.h#L28), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakintmaze_test.cpp#L40) |
| R3.5 | Outside of the maze, there are only walls | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame_test.cpp#L59), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.cpp#L93) |
| R3.6 | The start, exit, swords, prisoners, enemies and treasure chest are placed at dead ends | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmaze.cpp#L162) |
| R3.7 | The start is not too close to the exit: the distance between these, in a straight line, is more than 40% of the height of the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmaze.cpp#L182) |
| R3.8 | Of the dead ends without the start and exit, one third has a sword, one tenth has a prisoner and one quarter has an enemy, rounded down. If there is a dead end left, one has a treasure chest | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmaze.cpp#L167), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmaze.cpp#L246) |
| R3.9 | Each game has a new maze, also when playing the same difficulty again | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L163), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog_test.cpp#L41), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L282) |

## R4. Player

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The player starts at the start of the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.cpp#L25), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame_test.cpp#L89) |
| R4.2 | The player starts with a sword | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplayer.cpp#L10), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame_test.cpp#L94) |
| R4.3 | The player can walk up, down, left and right, one square at a time | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplayer.cpp#L109), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L63) |
| R4.4 | The player cannot walk through walls, nor out of the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmaze.cpp#L101), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L76) |
| R4.5 | The player is animated when walking. When not walking, the player stands still, looking in the direction last chosen | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplayer.cpp#L130), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.cpp#L200) |
| R4.6 | The player looks different with and without a sword | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.cpp#L208) |

## R5. Swords

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The player takes a sword by walking onto it, after which the sword is gone from the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.cpp#L361), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L69) |
| R5.2 | The player can carry one sword: a player that has a sword cannot walk onto another one | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L71), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmaze.cpp#L103) |
| R5.3 | A sword defeats one enemy, after which the sword is gone | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L102), [2](pics/InstructionScreen.png) |

## R6. Enemies and fights

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | Enemies near the player walk towards the player, over empty squares. All other enemies stand still | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmaze.h#L24), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmaze.cpp#L24) |
| R6.2 | Enemies are animated | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame_test.cpp#L147), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziaksession_test.cpp#L39) |
| R6.3 | A fight starts when the player walks onto an enemy, after which the enemy is gone from the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.cpp#L369) |
| R6.4 | A player that has a sword wins the fight and the game continues | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakterminal_test.cpp#L71), [2](pics/InstructionScreen.png) |
| R6.5 | A fight is animated, differently for a player with and without a sword | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakterminal_test.cpp#L58), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L83) |
| R6.6 | The player cannot walk during a fight | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplayer.cpp#L127), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L98) |

## R7. Prisoners

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A prisoner shows the way to the exit when the player walks onto it, after which the prisoner is gone from the maze | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakterminal_test.cpp#L34), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.cpp#L357) |
| R7.2 | The way to the exit is shown temporarily: 5 seconds for the desktop and browser version and 20 turns for the console version | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziaksession_test.cpp#L13), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L174), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakdisplay_test.cpp#L31), [4](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L267) |
| R7.3 | The way to the exit starts at the square where the player freed the prisoner | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.cpp#L48), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.h#L106) |
| R7.4 | While the way to the exit is shown, the player cannot walk onto another prisoner. After that, the player can | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L73), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziaksession_test.cpp#L25) |
| R7.5 | Prisoners are animated, at another pace than the enemies ([issue #14](https://github.com/richelbilderbeek/maziak/issues/14), [issue #20](https://github.com/richelbilderbeek/maziak/issues/20)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziaksession_test.cpp#L39), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame_test.cpp#L123), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakterminal_test.cpp#L15) |

## R8. Difficulty

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There are three difficulties: easy, medium and hard | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakdifficulty.h#L7) |
| R8.2 | The higher the difficulty, the bigger the maze ([issue #10](https://github.com/richelbilderbeek/maziak/issues/10)): 19 x 19 squares for easy, 499 x 499 squares for medium and 999 x 999 squares for hard | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L234), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog.cpp#L236) |
| R8.3 | The game starts with the difficulty set to easy | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L78), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog_test.cpp#L27) |

## R9. Menu screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R9.1 | The menu shows the three difficulties, start, instructions, about and quit | Done | [1](screenshots/GameMaziakMenu_3_3.png), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L160), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog.cpp#L184) |
| R9.2 | The selected difficulty has another color than the others | Done | [1](screenshots/GameMaziakMenu_3_3.png), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L175), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog.cpp#L186) |
| R9.3 | The up and down arrow keys select an easier and harder difficulty | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L78), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog_test.cpp#L198), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog_test.cpp#L27) |
| R9.4 | `S` starts the game, `I` shows the instructions, `A` shows the about screen, `Q` and `Escape` quit | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L123), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog_test.cpp#L185), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog_test.cpp#L51), [4](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog_test.cpp#L8), [5](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog_test.cpp#L75), [6](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog_test.cpp#L63) |
| R9.5 | Each item in the menu can be clicked with the mouse | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L98), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog.cpp#L51) |
| R9.6 | The menu shows a player and a fight, that look more dangerous at a higher difficulty | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L168), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog.cpp#L144), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog.cpp#L164) |
| R9.7 | The menu, instructions and about screen have a maze as background | Done | [1](screenshots/GameMaziakMenu_3_3.png), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L90), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziaksprites_test.cpp#L27) |
| R9.8 | After the instructions, the about screen ([issue #7](https://github.com/richelbilderbeek/maziak/issues/7)) and a game, the menu is shown again | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L98), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L199) |

## R10. Instructions and about screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R10.1 | The instructions show the player, exit, enemy, sword and prisoner, with what these do, and what happens when these meet | Done | [1](pics/InstructionScreen.png), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L121), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakinstructionsdialog.ui#L36) |
| R10.2 | The about screen shows the version, the copyright, where to download the game and the license | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmenudialog.cpp#L52), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L86) |

## R11. Maze screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R11.1 | In the desktop version, the maze is shown full screen | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L139) |
| R11.2 | The player sees 11 x 11 squares of the maze, with the player in the center | Done | [1](screenshots/GameMaziak_3_3.png), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L405), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakmenudialog.cpp#L296), [4](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakterminal.cpp#L144) |
| R11.3 | In the desktop and browser version, the player walks with the arrow keys and goes back to the menu with `Escape` | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L139), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L98), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakdisplay_test.cpp#L40) |
| R11.4 | The game is drawn 60 times per second | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L373), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakdisplay.cpp#L48) |
| R11.5 | The game goes at a speed that a human can follow | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziaksession.h#L13), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziaksession_test.cpp#L52) |
| R11.6 | There is a tile with a treasure chest ([issue #19](https://github.com/richelbilderbeek/maziak/issues/19)). The player takes it by walking onto it, after which it is gone from the maze. Taking it has no other effect, similar to the game that Maziak is based on | Done | [1](screenshots/GameMaziakTreasure_3_3.png), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L296), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L186) |

## R12. End of game screens

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R12.1 | The game over screen shows the text 'Game over' and a tombstone | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L218), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakgameoverdialog.ui#L30) |
| R12.2 | The game won screen shows the text 'Congratulations' and a cheering player ([issue #9](https://github.com/richelbilderbeek/maziak/issues/9)) | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L199), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakgamewondialog.ui#L30) |
| R12.3 | The cheering player is animated | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L199), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakgamewondialog_test.cpp#L10) |
| R12.4 | Both screens can be closed with any key or mouse click, after 2.5 seconds | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp_test.cpp#L199), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakgameoverdialog.cpp#L21), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakgamewondialog.cpp#L27) |
| R12.5 | Both screens scale the pictures in a blocky, retro way | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L106), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakgameoverdialog.cpp#L53), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/qtmaziakgamewondialog.cpp#L75) |

## R13. Console version

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R13.1 | The game can be played in a console, with the maze drawn as text | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L143), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakterminal.cpp#L131) |
| R13.2 | The keys are `w` (up), `a` (left), `s` (down), `d` (right) and `q` (quit), followed by enter. Any other key waits | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakterminal.cpp#L70), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L145) |
| R13.3 | Pressing only enter shows the keys | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L150), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakterminal.cpp#L56) |
| R13.4 | At the end of the game, it shows 'You won the game' or 'GAME OVER' | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L124) |
| R13.5 | The command-line arguments `--about`, `--help`, `--history` and `--version` show information about the game | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmenudialog.cpp#L23), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakplay_test.cpp#L171) |

## R14. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R14.1 | The code is at <https://github.com/richelbilderbeek/maziak> | Done | [1](https://github.com/richelbilderbeek/maziak) |
| R14.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/MaziakDesktopSfml.pro#L8) |
| R14.3 | The game logic is separate from the user interface | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakgame.h#L24), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziaksession.h#L17) |
| R14.4 | The desktop version uses SFML 2 ([issue #17](https://github.com/richelbilderbeek/maziak/issues/17)), the browser version uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/MaziakDesktopSfml.pro#L40), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/check_build.yaml#L63), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/build_wasm.yaml#L36) |
| R14.5 | The code compiles without warnings | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/MaziakDesktopSfml.pro#L13), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/MaziakDesktopQt.pro#L12), [3](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/MaziakConsoleTest.pro#L12) |
| R14.6 | The speed of the desktop version can be measured with the command-line argument `--profile`, which shows the biggest maze for 10 seconds | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/main_sfml.cpp#L12), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/sfmlmaziakapp.cpp#L383) |
| R14.7 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/LICENSE), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/maziakmenudialog.cpp#L60) |

## R15. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R15.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/build_linux.yaml), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/build_windows.yaml) |
| R15.2 | The game can be played in a web browser | Done | [1](play.md), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/build_wasm.yaml) |
| R15.3 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/maziak) | Done | [1](devlog.md) |
| R15.4 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/release_itch.yaml), [2](devlog.md) |
| R15.5 | A new release is created when a version tag is pushed, with the desktop version for Linux and Windows and the browser version. A CI script checks that the game has the same version as the tag | Done | [1](https://github.com/richelbilderbeek/maziak/blob/main/.github/workflows/release.yaml), [2](https://github.com/richelbilderbeek/maziak/releases) |

## R16. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R16.1 | A CI script checks that the game builds and that its tests pass, for the game logic, the desktop version and the browser version | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/check_build.yaml) |
| R16.2 | A CI script checks that the code coverage of the game logic is 100% | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/check_build.yaml#L52) |
| R16.3 | A CI script checks that the browser version starts, by starting a game in a browser | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/build_wasm.yaml#L52), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/scripts/check_wasm_build.py) |
| R16.4 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/check_markdown.yaml) |
| R16.5 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/check_spelling.yaml) |
| R16.6 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/check_links.yaml) |

## R17. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R17.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/zensical.toml), [2](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/.github/workflows/create_zensical_website.yaml) |
| R17.2 | The 'Play' page has the game, playable in the browser, and tells which keys to use | Done | [1](play.md) |
| R17.3 | The 'Screenshots' page has screenshots of the game, of the current and older versions | Done | [1](screenshots.md) |
| R17.4 | The 'History' page has the history of the game and links to the original game | Done | [1](history.md) |
| R17.5 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](devlog.md) |
| R17.6 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/maziak/blob/d9282e77082e5b96cb1f3c1bc0d01639fbc6f10f/docs/javascripts/goatcounter.js#L1) |

<!-- markdownlint-enable MD013 -->
