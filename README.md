# so_long

## 📚 Project Overview
**so_long** is a small 2D game project in C where the player navigates a map, collects items, and reaches an exit. The goal of this project is to practice using 2D arrays, file parsing, and graphical rendering with the MiniLibX library.

---

## 📌 Requirements
- Must be written in C.  
- Uses the MiniLibX (MLX) library for graphical rendering.  
- Loads a map from a `.ber` file with the following rules:
  - Rectangular map with walls surrounding the map.  
  - Player (`P`), collectibles (`C`), and exit (`E`) must be present.  
- Handles player movement and game logic:
  - Collect all items to unlock the exit.  
  - Player cannot move through walls.  
- Proper error handling for invalid maps or files.  

---

## ⚙️ Features
- Reads and validates map files.  
- Renders a 2D grid using MiniLibX images.  
- Player movement with keyboard controls.  
- Collectibles count and exit management.  
- Tracks the number of moves made by the player.  

---

## 🛠 Installation
1. Clone the repository using GitHub CLI:
```bash
gh repo clone eng-juliet/so_long
cd so_long
```

2. Build the library using the Makefile:
```bash
make
```

3. Optional cleanup:
```bash
make clean   # Removes object files
make fclean  # Removes object files and libft.a
```
4. Run the game:
```bash
./so_long maps/<map_file>.ber
```

## 📝 Author
**Juliet Haddadin** – 2025

