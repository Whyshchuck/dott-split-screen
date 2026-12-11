# Day of the Tentacle – split screen for two players, two mice

Two players at one computer, each with a mouse of their own and a kid of their own, each in their own century, side by side on one screen.

![Bernard on the left, Hoagie on the right](screenshot.png)

## How to play

1. Download `dott-split-screen.zip` from [Releases](../../releases) and unpack it anywhere.
2. Copy your own copy of Day of the Tentacle into the folder `game` (the files `TENTACLE.000`, `TENTACLE.001` and `MONSTER.SOU`).
3. Plug in two mice and start `Day of the Tentacle - 2 players.exe`.

The game is not included. Windows only for now.

## How it plays

- The intro and the prologue are played by one person on the whole screen. When Hoagie lands in the past the screen splits: Bernard on the left, Hoagie on the right. Each player clicks once with their own mouse (left player first) and that mouse is theirs from there on.
- Things travel between the kids the way the game meant it: flush them down the Chron-O-John, or give them to the other kid's portrait.
- Cutscenes and dialogs play on the half of the player who started them; the other player goes on playing.
- You can switch to the third kid, the one nobody plays, but not to the other player's.
- You hear the music of whoever walked into another room last.
- `F5` opens the game's own menu, one for both players (save, load, volume, quit). `F10` quits. The keyboard belongs to whoever clicked last.
- At the very end, when the kids are together again, the game goes back to one screen.

Any edition that ScummVM plays should do; the English CD version and a Polish one were tried. Saved games of one edition do not load in another.

## Known rough edges

- A couple of cutscenes that glance at another century still show the other player's kid for a moment.
- The settings in the menu (volume, text speed) reach the left half only.
- The end of the game was tried only as far as its first scene.

## How it works

It is a patched [ScummVM](https://www.scummvm.org) started twice. Each copy runs the whole game but stays with one kid; whatever a copy changes in the world (the game's flags, the state and owner of every object, where the kids are) is sent to the other. Both copies show themselves in one window, and each listens to one mouse, read directly from the device.

- The patched ScummVM: **[Whyshchuck/scummvm](https://github.com/Whyshchuck/scummvm/tree/dott-coop)**, branch `dott-coop` (everything is in `engines/scumm/coop*`).
- This repository: the program that starts the two copies (`starter/`), the text that goes into the package (`package/`) and the script that builds it all (`build.sh`).

## Building it yourself

With [MSYS2](https://www.msys2.org) (MinGW 64-bit: `gcc`, `make`, `SDL2`, `flac`, `libvorbis`, `libmad`):

```
git clone -b dott-coop https://github.com/Whyshchuck/scummvm
bash build.sh
```

The package ends up in `out/dott-split-screen`.

## Thanks

To Janez Kranjc, whose [multiplayer Maniac Mansion](https://github.com/janezkranjc/maniac-mansion-multiplayer) started this, and to the ScummVM team.

Day of the Tentacle is © LucasArts / Lucasfilm Games. This is a fan project, not connected with them or with the ScummVM team. The code here is under the GNU General Public License, version 3 or later, as ScummVM is.
