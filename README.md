# so_long

<p align="center">
  <img src="img/solong.png">  
</p>


**A 2D Maze Game Developed in C Using MiniLibX**

`so_long` is a 42 School project focused on developing a simple 2D game using the C programming language and the MiniLibX graphics library.

The objective is to navigate a player through a map, collect all collectibles, and reach the exit while avoiding walls.

The project focuses on graphical programming, event handling, map parsing, path validation, memory management, and working with a graphics library in C.

## Features

- 2D graphical game using MiniLibX.
- Tile-based map rendering.
- Player movement using `W`, `A`, `S`, and `D`.
- Player direction changes based on movement.
- Wall collision detection.
- Collectible collection system.
- Exit unlocks after collecting all collectibles.
- Real-time movement counter.
- Map validation and error handling.
- Path validation using the Flood Fill algorithm.
- Window closing and keyboard event handling.
- XPM image loading for game assets.

## Gameplay

The objective is to collect every collectible item (`C`) on the map and then reach the exit (`E`).

The player cannot move through walls (`1`). Every successful movement increments the movement counter, which is displayed in the terminal.

When all collectibles have been collected, the player can reach the exit to complete the game.

## Controls

| Key | Action |
|---|---|
| `W` | Move Up |
| `A` | Move Left |
| `S` | Move Down |
| `D` | Move Right |
| `ESC` | Exit the game |
| Window Close | Close the game |

## Map Format

The game uses `.ber` files to define the game map.

Each character represents a specific game element:

| Character | Element | Description |
|---|---|---|
| `1` | Wall | Blocks player movement |
| `0` | Floor | Walkable area |
| `P` | Player | Starting position |
| `C` | Collectible | Item that must be collected |
| `E` | Exit | Game exit |

### Example Map

```text
111111111111
1P0000000001
100C00000001
100011100001
100000000C01
100000000E01
111111111111
```

## Map Validation

Before starting the game, the program validates the provided map to ensure it follows the required rules.

The validation process includes:

- **File Extension:** The map file must use the `.ber` extension.
- **Rectangular Shape:** Every row must have the same width.
- **Valid Characters:** Only `1`, `0`, `P`, `C`, and `E` are accepted.
- **Enclosed Map:** The map must be surrounded by walls.
- **Player Count:** Exactly one player must exist.
- **Exit Count:** Exactly one exit must exist.
- **Collectibles:** At least one collectible must exist.
- **Valid Path:** The player must be able to reach every collectible and the exit.

### Path Validation – Flood Fill

The project uses the Flood Fill algorithm to verify map accessibility.

The algorithm works by:

1. Creating a copy of the original map.
2. Finding the player's starting position.
3. Starting the Flood Fill algorithm from the player's position.
4. Exploring accessible neighboring cells in four directions.
5. Marking visited cells to prevent revisiting them.
6. Checking whether any collectible or exit remains unreachable.

If an exit or collectible cannot be reached, the map is rejected.

## Project Structure

```text
so_long/
│
├── main.c
├── so_long.h
│
├── check_content_map.c
├── handle_map.c
├── playable_map.c
├── play_map.c
│
├── start_mlx.c
├── handle_key.c
│
├── error_so_long.c
├── free_helpers.c
│
├── assets/
│   ├── wall.xpm
│   ├── floor.xpm
│   ├── exit.xpm
│   ├── collect.xpm
│   ├── player_left.xpm
│   ├── player_right.xpm
│   ├── player_up.xpm
│   └── player_down.xpm
│
├── libft/
│
└── Makefile
```

## Graphics and Rendering

The graphical interface is implemented using MiniLibX.

The game uses XPM image files to represent its elements:

- Wall
- Floor
- Exit
- Collectible
- Player in four directions

Each map tile is rendered using a `64 × 64` pixel image.

The rendering system draws the map and updates the player's position and direction when keyboard events occur.

## Game Logic

### Movement System

The movement system processes keyboard input and calculates the player's next position.

Before updating the player's coordinates, the program checks whether the destination tile is a wall.

If the destination is valid:

- The player's position is updated.
- The movement counter increases.
- The collectible system checks the new position.
- The game window is refreshed.

### Collectible System

When the player moves onto a collectible:

- The collectible is removed from the map.
- The remaining collectible counter decreases.

### Exit System

The exit can only complete the game when the remaining collectible count reaches zero.

Once the player reaches the exit with all collectibles collected, the game displays a completion message and terminates the game loop.

## Compilation

Clone the repository:

```bash
git clone <repository-url>
cd so_long
```

Build the project using the provided Makefile:

```bash
make
```

## Usage

Run the game with a valid `.ber` map:

```bash
./so_long maps/map.ber
```

Replace `maps/map.ber` with the path to your map file.

## Technologies & Concepts

- **C Programming Language**
- MiniLibX
- XPM Image Format
- 2D Graphics Rendering
- Event Handling
- Keyboard Input Processing
- Map Parsing and Validation
- Flood Fill Algorithm
- Collision Detection
- Dynamic Memory Allocation
- File Handling
- Makefile

## Learning Objectives

This project provides practical experience with:

- Building a graphical application in C.
- Using MiniLibX to create windows and render images.
- Handling keyboard and window events.
- Parsing and validating structured map files.
- Implementing pathfinding validation using Flood Fill.
- Managing player movement and collision detection.
- Managing dynamically allocated memory.
- Organizing a multi-file C project.

## Resources

- MiniLibX documentation  
  https://harm-smits.github.io/42docs/libs/minilibx
- X11 protocol and events  
  https://www.x.org/releases/X11R7.6/doc/xproto/x11protocol.html#events
- MiniLibX events reference  
  https://harm-smits.github.io/42docs/libs/minilibx/events.html
- X11 key symbols  
  https://cgit.freedesktop.org/xorg/proto/xorgproto/tree/include/X11/keysymdef.h

