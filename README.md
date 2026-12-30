<div align="center">

# Doom of Chess

**The open-source Doom engine, running on chess boards.**

Every pixel is a chess piece or an empty square.<br>
Every calculation is worked out by rooks sliding along a board.

### [Play it in your browser](https://yepimakira.github.io/doom-of-chess/)

Free, with nothing to install.

<img src="images/level6.png" width="820" alt="Level 6: a wall of 1,000 chess boards showing a zombie in front of a chain-link fence">

The picture is 40 × 25 boards, or 320 × 200 squares. Up close, it is all chessmen:


<img src="images/closeup.png" width="820" alt="Close-up of the pistol, with each square holding a queen, rook, knight, bishop or nothing">

</div>

<br>

**Contents:** [Chapters](#chapters) · [Controls](#controls) · [What you need](#what-you-need) · [How the chess works](#how-the-chess-works) · [Build it yourself](#build-it-yourself) · [Credits and licences](#credits-and-licences)

## Chapters

68 levels in seven chapters. New Game asks which one to start.

| | Chapter | Levels |
|:-:|---|---|
| 1 | Outpost Outbreak | 9 |
| 2 | Military Labs | 9 |
| 3 | Event Horizon | 9 |
| 4 | Double Impact | 9 |
| 5 | Hydroelectric Plant | 32 levels in a row, from the first |
| 6 | Railroads | The same 32, starting at level 12 |
| 7 | Under Realm | The same 32, starting at level 21 |

Chapters 5 to 7 have a double shotgun and monsters that the first four do not.

| Choosing a chapter | Palace of Red, level 27 of the long campaign |
|:-:|:-:|
| ![The chapter list](images/chapters.png) | ![A chequered hall under a red sky, with monsters at the far end](images/palace.png) |

## Controls

| Action | Keyboard and mouse | Touch |
|---|---|---|
| Look around | Mouse (click the game first), or left and right arrows to turn | Drag sideways on the left half to turn |
| Move | W S, or up and down arrows | Drag up or down on the left half |
| Sidestep | A D | |
| Run | Shift | |
| Fire | Click or Space | Tap the lower right |
| Open doors, use switches | E | Tap the upper right |
| Start the level again after dying | E | Tap the upper right |
| Weapons | 1 to 7 | |
| Map | Tab | |
| Open the menu, or go back | Esc | Tap Menu |
| Choose in a menu | Up and down arrows, then Enter | Drag up or down on the left half, then tap the lower right |

The first click locks the mouse to the game. Esc lets it go and opens the menu; clicking the game again closes the menu and carries on. Mouse speed is under Options. The game pauses while the menu is open, and opens it by itself when you switch to another tab.

A saved game with no name typed is named after its chapter and level. On a touch screen, when the game asks for Y or N, a tap on the lower right means yes and Menu means no.

## What you need

- A browser with WebGL 2 and WebAssembly SIMD, such as a current Chrome, Edge, Firefox or Safari. The game has been tested in Chromium only.
- A 14 MB download. The whole game is one file, so you can also save [`index.html`](index.html) and play it offline.

It aims for 35 frames a second. Saved games stay in the browser you saved them in. There is no sound.

## How the chess works

### Calculating

A board is one 64-bit number, one bit for each square. The only question ever asked is one the rules of chess answer: *which squares can this rook reach before something is in its way?*

Here is an AND gate on one file. If A is 1, a rook stands on the first rank. If B is 0, a pawn stands in front of it. The rook reaches the third rank only when A **and** B are both 1.

```
        A=1 B=1     A=1 B=0     A=0 B=1     A=0 B=0
rank 3     x           .           .           .       x = the rook gets here, the answer is 1
rank 2     .           P           .           P
rank 1     R           R           .           .
```

A board has eight files, so it holds eight gates. OR, XOR and "choose A or B" are built the same way.

Adding needs carries, and a rook on a rank is a carry. It starts where a carry is born, slides past the columns that pass it on, and stops at a man where it dies. Subtracting, comparing, multiplying and dividing are all built from these boards. Both kings are on every board, and the positions are legal chess positions.

[`tools/chessify.py`](tools/chessify.py) takes the compiled engine and replaces every integer add, subtract, multiply, divide, shift by a variable amount, comparison and logic instruction with a call to those boards, which are in [`src/gates.cpp`](src/gates.cpp).

### Drawing

Each of the 64,000 squares is its own small game: two kings and a pawn that is one move from promoting. The colour the engine wants decides which side moves and whether the pawn becomes a queen, rook, bishop or knight. Small and large pieces, in black or white, cover more or less of the square, and 32 differently painted sets of men supply the colours.

### What is not chess

- Moving numbers around: loading, storing, branching, and shifts and masks by a fixed amount. In a real chip these are wires, not gates.
- Setting up each board, and sliding the rooks, which your processor does with its own instructions.
- The page around the game: the clock, keys, mouse, saved games, and painting the pieces on the screen with WebGL.

## Build it yourself

You need Python 3, Node 22, and `freedoom1.wad` and `freedoom2.wad` from [Freedoom 0.13.0](https://github.com/freedoom/freedoom/releases/tag/v0.13.0).

```sh
git clone https://github.com/yepimakira/doom-of-chess
cd doom-of-chess
python3 -m venv .venv && source .venv/bin/activate
pip install ziglang==0.17.1 numpy pillow chess
mkdir -p build

# join the two sets of levels and redraw the lettering
python3 tools/cutwad.py path/to/freedoom1.wad path/to/freedoom2.wad build/game.wad

# make build/engine.wasm and build/chess.wasm
bash tools/build.sh

# make index.html
python3 tools/page.py
```

`build/engine.wasm` is the same game with ordinary arithmetic, for comparison.

To repaint the chess sets after changing the graphics, run `node tools/frames.mjs build/frames.bin` and `python3 tools/paint.py build/frames.bin`, then build again. This picks the colours afresh, so the finished page will differ from the one here.

### Checks

```sh
# about a million chess calculations against the processor's own
bash tools/gates.sh && node tools/testgates.mjs

# both builds must draw identical frames, on all 68 levels
node tools/compare.mjs 0 1

# start and play every level
node tools/levels.mjs build/chess.wasm 0 1 120

# play chapter 5 from start to end
node tools/story.mjs build/chess.wasm 5

# save and load across chapters
node tools/saves.mjs build/chess.wasm

# random play: first seed, number of runs, length
node tools/fuzz.mjs build/chess.wasm 1 5 300

# are the boards legal chess?
bash tools/gates.sh -DTRACE build/trace.wasm && node tools/legal.mjs && python3 tools/legal.py
```

The last check hands 2,800 boards to [python-chess](https://python-chess.readthedocs.io/), a separate chess program, which checks that each position is legal and that the rooks reach the same squares.

## Files

| Path | What it is |
|---|---|
| `index.html` | The finished game |
| `CREDITS.txt` | Who made this game, and the people who made Freedoom |
| `src/gates.cpp` | All the chess: arithmetic and picture |
| `src/page.html` | The page: controls and drawing |
| `engine/` | The Doom engine, adapted for the wall |
| `tools/` | Building and checking |

## Credits and licences

- **Doom of Chess:** created by [yepimakira](https://github.com/yepimakira).
- **Engine:** [doomgeneric](https://github.com/ozkl/doomgeneric), based on Chocolate Doom and the Doom source code released by id Software. GNU GPL v2.
- **Levels and artwork:** [Freedoom](https://freedoom.github.io) 0.13.0, a free replacement for Doom's data. BSD licence. Everyone who made Freedoom is listed in [`CREDITS.txt`](CREDITS.txt). The small lettering, menu headings and title were redrawn for this project, and a few messages were shortened to fit.
- **Everything else here:** GNU GPL v2, see [`LICENSE`](LICENSE).

The full texts are in [`LICENSES.txt`](LICENSES.txt). This is a fan project, not connected with id Software or the Freedoom project. It contains none of the original game's levels, artwork or sound.
