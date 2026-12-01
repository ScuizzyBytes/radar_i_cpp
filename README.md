# 📡 RADAR // 70×6 TERMINAL SIGNAL SCANNER

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20Terminal-111111?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Active%20Prototype-00FF88?style=for-the-badge)
![Author](https://img.shields.io/badge/Author-ScuizzyBytes-FF2A85?style=for-the-badge)

> Raw terminal telemetry loop rendering live random signal blips across a flat `70×6` character grid in C++. Built for rapid low-level terminal experimentation, timing control, and memory layout practice.

---

## About

A lightweight C++ console pulse utility that maintains a `70×6` radar field (`420` cells) initialized with `.` markers and injects randomized ASCII symbols (`@`, `#`, `$`, `%`, `&`, `*`, `+`, `-`, `=`, `?`, `!`, `^`, `~`) at random coordinates every `750 ms`. Every tick prints the grid, live tick counter, active symbol, and a `70`-character horizontal divider before clearing the screen.

---

## Architecture & Tech Stack

* **Language & Standard:** Modern C++ (`g++` with C++17/C++20)
* **Memory Layout:** Contiguous flat `std::vector<char>` of size `width * height` (`70 * 6 = 420`) accessed via row-major indexing (`y * width + x`)
* **Randomness Engine:** `std::random_device` seeding `std::mt19937` paired with `std::uniform_int_distribution<size_t>` for grid indices and symbol selection
* **Timing & Loop Control:** `std::chrono::milliseconds(750)` and `std::this_thread::sleep_for` inside a continuous `while (true)` render loop

```text
[ std::random_device ] ---> [ std::mt19937 ]
                                    |
        +---------------------------+---------------------------+
        |                                                       |
        v                                                       v
uniform_int_distribution(0..419)                     uniform_int_distribution(0..12)
        |                                                       |
        +---------------------------+---------------------------+
                                    |
                                    v
                  radar[y * width + x] = random_char[idx]
                                    |
                                    v
             Render 70x6 Grid -> Tick & Char -> sleep(750ms) -> clear()
```

---

## Key Features

* **Flat 2D-in-1D Buffer:** Stores the entire `70×6` radar matrix in a single contiguous `std::vector<char>` instead of nested vectors.
* **Mersenne Twister Sampling:** Uses `std::mt19937` and `uniform_int_distribution<size_t>` for unbiased index and symbol picking without signed/unsigned index mismatches.
* **Live Tick & Signal Readout:** Displays `Count`, the latest injected character, and a dynamic `70`-dash separator (`pol`) on every cycle.
* **750 ms Cadence:** Paces frame updates cleanly using `std::chrono` and `std::this_thread::sleep_for`.

---

## Quick Start

### 1. Save & Compile

Save the source code as `radar.cpp` and compile with warnings enabled:

```bash
g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic radar.cpp -o radar
```

### 2. Run

```bash
./radar
```

Press `Ctrl + C` in the terminal to stop the loop.

---

## Roadmap

* [x] Flat `70×6` `std::vector<char>` grid with row-major indexing
* [x] `mt19937` random coordinate and symbol injection with tick telemetry
* [ ] Replace `system("clear")` with `\033[H` cursor positioning to eliminate screen flicker
* [ ] Add signal decay / target clearing so blips don't permanently accumulate across ticks
* [ ] Upgrade from random blips to smooth `(x, y)` motion and directional radar sweep

---

## Author & License

Built by **Misha** (`ScuizzyBytes`) as part of hands-on C++ systems and terminal programming practice. Released under the **MIT License**.
