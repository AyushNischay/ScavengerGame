# ScaConsole Backend:
+- Location-based progression: each clue unlocked at a new themed location.
+- Random star## Extending
+- Add or modify locations & clues inside `clue_load_all` in `src/clue.c`.
+- Expand the `CLUE_POOL` array in `src/clue.c` to add more riddles.
+- Adjust time limit via `GAME_TIME_SECONDS` in `game.h`.
+- Customize penalties in `scoring.h` (wrong / hint tiers).
+- Expand to non-linear progression by replacing `next_location_id` logic with an adjacency list.

For large-scale refactors (branching maps, inventory, events), see `DESIGN.md` & `FLOWCHARTS.md`.cation (player is placed in one of the available locations at start).
+- Sequence of 5 riddles (randomly selected from a pool of 15+ clues for replayability).
+- Command parser: `solve`, `hint`, `score`, `help`, `quit`.
+- Timer (default 5 minutes) – game ends when time expires or all clues are solved.
+- Scoring: base points per clue, wrong answers deduct points (cannot go below zero).
+- Tiered hints (cost escalation: 5 / 10 / 15 points).unt

A terminal + (optional) web UI scavenger / riddle adventure written in C (C99) with a progressive clue/location system. The current build includes a console game plus a static browser-based frontend prototype located in `web/` for future backend integration.

## Features (Current)
Console Backend:
- Location-based progression: each clue unlocked at a new themed location.
- Random starting location (player is placed in one of the available locations at start).
- Sequence of 5 riddles (expandable).
- Command parser: `solve`, `hint`, `score`, `help`, `quit`.
- Timer (default 5 minutes) – game ends when time expires or all clues are solved.
- Scoring: base points per clue, wrong answers deduct points (cannot go below zero).
- Tiered hints (cost escalation: 5 / 10 / 15 points).

Web Frontend Prototype (`web/`):
- Responsive HTML/CSS/JS interface (no backend coupling yet).
- Title screen (Start / Rules / Exit), game HUD (score, clue index, timer), progress list.
- Hint + answer input, animated modal for rules, end-game overlay.
- Modular JS state ready for future `fetch()` integration with C backend (placeholder endpoints noted).

## Planned Next Phases
- Branching & optional non-linear graph of clues.
- Procedural clue text generation (seeded, reproducible).
- Persistence (save/load), combo scoring, adaptive difficulty.
- Hazard / event system & optional survival mode.
- Hot-seat or asynchronous multi-session scoreboard.
- Web service layer exposing JSON endpoints consumed by the frontend (`/game/init`, `/game/solve`, `/game/hint`).

## Build Instructions (Console Backend)
### Windows (MSYS2 / MinGW / clang)
```sh
make
```
If `make` is not available, compile manually (example with gcc):
```sh
gcc -std=c99 -Wall -Wextra -pedantic -O2 -Iinclude src/*.c -o scavenger
```
Run:
```sh
./scavenger
```
For native PowerShell (without MSYS), you can install `mingw-w64` or use clang from LLVM and adjust the commands similarly.

### Linux / macOS
```sh
make
./scavenger
```

## Console Gameplay
Each location holds at most one active clue. Solve to auto-travel to the next location. Commands:
- `solve <answer>` – attempt to solve the present clue.
- `hint` – view next hint (score penalty).
- `score` – show current score.
- `help` – reprint help.
- `quit` – exit the session.

Answers are case-insensitive; whitespace is trimmed.

Game ends when:
- All clues are solved (win), or
- Timer reaches zero (timeout).

Scoring:
- Correct: +base points per clue (config in `clue.c`).
- Wrong: -10 points (floor at 0).
- Hints: escalating penalties (5 / 10 / 15).

Timer length can be changed by modifying `GAME_TIME_SECONDS` in `game.h`.

## Web Frontend (Prototype)
The `web/` directory contains a static interface you can open in a browser.

### Launching the Frontend
Option 1 (quick open): open `web/index.html` directly in a browser (local JS works, no backend calls).

Option 2 (recommended for C backend integration later): serve via a lightweight HTTP server.
```sh
# Python 3 (example)
cd web
python -m http.server 8080
# Browse: http://localhost:8080
```

### Planned Backend Integration Endpoints
- `GET /game/init` → initial state `{ clues[], time, score }`
- `POST /game/solve { id, answer }` → `{ correct, deltaScore, solved }`
- `POST /game/hint { id }` → `{ hint, penalty }`

These are stubbed in `web/script.js` as comments to be implemented.

## Code Structure
```
include/      Public headers
src/          C source files (backend logic)
tests/        Basic test harness
web/          Frontend prototype (HTML/CSS/JS)
DESIGN.md     Extended modular system design (future phases)
FLOWCHARTS.md Flow diagrams & architecture visuals
```

Key structs in `game.h` (current simplified mode):
- `Location` – id, name, description.
- `Clue` – per-location riddle, answer, hints, next location pointer.
- `PlayerState` – current location id, score, total clues solved.
- `GameState` – aggregate state (locations, clues, timer fields).

## Extending
- Add or modify locations & clues inside `clue_load_all` in `src/clue.c`.
- Adjust time limit via `GAME_TIME_SECONDS` in `game.h`.
- Customize penalties in `scoring.h` (wrong / hint tiers).
- Expand to non-linear progression by replacing `next_location_id` logic with an adjacency list.

For large-scale refactors (branching maps, inventory, events), see `DESIGN.md` & `FLOWCHARTS.md`.

## License
(Choose a license if releasing publicly, e.g., MIT.)
"# ScavengerGame" 
