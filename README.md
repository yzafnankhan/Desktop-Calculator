# Raylib Scientific Calculator (`gui.cpp`)

A simple, single-file C++ desktop calculator built with **raylib**. It uses a plain black, white, and gray layout so the code stays easy to read, explain, and demo.

## Features

* **Live expression display:** Shows what you type (for example, `8*2`) and switches to the result when you press `=`.
* **Basic arithmetic:** Addition (`+`), subtraction (`-`), multiplication (`*`), and division (`/`) with `0` division protection.
* **Scientific functions:** Underroot (`√`), `sin`, `tan`, and base-10 `log`.
* **`SHF` mode:** Toggles secondary functions (`x^2`, `asin`, `atan`, and `10^x`), then turns off automatically after one calculation.
* **Clear & error handling:** `C` resets the calculator, and invalid inputs display `Error`.

## Project Structure

```text
.
├── gui.cpp
└── README.md

```

## How to Build and Run

### Windows (VS Code / `g++` with raylib)

```bash
g++ gui.cpp -o gui.exe -IC:\raylib\raylib\src -LC:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
.\gui.exe

```

### Linux

```bash
g++ gui.cpp -o gui -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./gui

```

## Demo Notes

* `sin`, `tan`, `asin`, and `atan` use **radians**.
* If raylib's default font does not render `√` on your machine, swap `"√"` back to `"sqrt"` in `gui.cpp`.
