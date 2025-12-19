# 🟡 Pac-Man Console Game (C)

A **console-based Pac-Man game** developed entirely in **C** within **4 days** to help my friends complete their **first-year programming project**.
This project focuses on **core C programming concepts**, game logic, and file handling rather than graphics.

---

## 📸 Preview

```
############################
#............##............#
#.####.#####.##.#####.####.#
#P.......................G.#
############################
Score: 120   Lives: 3
```

---

## 🚀 Features

* 🎮 Classic Pac-Man gameplay (console-based)
* 👤 User **Registration & Login System**
* 💾 **Save & Resume Game**
* 👻 Multiple ghosts with chasing & random AI
* ⚙️ Settings (controls & ghost count)
* 🎚 Difficulty selection (Easy / Hard)
* 📊 High score tracking
* ⏸ Pause during gameplay
* 🗑 User account deletion
* 🖥 Full-screen console mode (Windows)

---

## 🎮 Controls

| Key                  | Action            |
| -------------------- | ----------------- |
| Arrow Keys / W A S D | Move Pac-Man      |
| P                    | Pause & Save Game |
| Q                    | Quit Game         |

*(Controls can be changed in Settings)*

---

## 🧠 Game Rules

* Eat all dots (`.`) to win
* Avoid ghosts (`1–6`)
* Power pellets (`O`) make ghosts vulnerable
* Lose a life on ghost collision
* Game ends when lives reach zero

---

## 🛠 Tech Stack

* **Language:** C
* **Platform:** Windows (Console)
* **Compiler:** GCC / MinGW

### Libraries Used

```
stdio.h
conio.h
stdlib.h
windows.h
time.h
stdbool.h
string.h
ctype.h
```

> ⚠️ Windows-only due to `windows.h` and `conio.h`

---

## 📂 Project Structure

```
PacMan/
│── main.c          # Game source code
│── users.csv       # User data & highscores
│── savegame.dat    # Saved game state
│── README.md
```

---

## 💾 Data Handling

* **users.csv**

  * Username
  * Name
  * Password
  * User Code
  * High Score
  * Last Played Time

* **savegame.dat**

  * Game map
  * Player position
  * Score & lives
  * Ghost positions

---

## 🧪 Build & Run

### Compile

```bash
gcc main.c -o pacman
```

### Run

```bash
pacman
```

> Use **MinGW** or any Windows-based GCC compiler

---

## 🎯 Learning Objectives

This project helps beginners learn:

* Structures & arrays
* File handling (CSV & binary)
* Keyboard input handling
* Game loop implementation
* Basic AI logic
* Modular and readable C code

---

## ⏱ Development Details

* **Built in:** 4 Days
* **Purpose:** Assist friends with **first-year C project**
* **Focus:** Logic, clarity & learning

---

## ⚠️ Disclaimer

This project is created **for educational purposes only**.
It is **not an official Pac-Man game** and does not claim any trademarks.

---

## 🙌 Author

**Prasid Gautam**

