# PF-GUI-250201080-BSCS07A - Pixel Art Gallery Card

Student Name: Hamza Naeem

Roll Number: 250201080

Section: BSCS-07A


## GUI Library
Raylib 6.2 (C++, MinGW-w64)

## Build & Run
```powershell
g++ main.cpp -o PixelArtCard.exe -std=c++17 -mconsole -IC:/raylib/raylib-6.2_win64_mingw-w64/include -LC:/raylib/raylib-6.2_win64_mingw-w64/lib -lraylib -lopengl32 -lgdi32 -lwinmm
.\PixelArtCard.exe
```

## Description
This project is a 16x16 pixel art gallery card depicting a **Cozy House**.
The artwork is stored in a 2D integer array, where each number represents a color code.
The program uses nested loops to draw each cell, a `switch` statement to map each code to a color,
and a `countPixels()` function that scans the array to count each color's pixels, so no counts are hardcoded.
The legend shows each color's name, swatch, and pixel count, and the summary includes total cells,
artwork pixels, and the number of colors used.
