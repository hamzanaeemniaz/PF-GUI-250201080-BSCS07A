// main.cpp - Pixel Art Gallery Card (Raylib)
// Student: Hamza Naeem | Roll No: 250201080 | Section: BSCS-07A
#include "raylib.h"
#include <string>

// ---------- Constants ----------
const int SCREEN_W   = 960;
const int SCREEN_H   = 720;
const int GRID       = 16;   // 16 x 16 grid
const int CELL       = 24;   // size of each cell in pixels
const int NUM_COLORS = 8;    // codes 0..7

// ---------- UI colors ----------
const Color BG_COLOR   = {12, 14, 22, 255};
const Color PANEL      = {24, 28, 40, 255};
const Color EDGE       = {90, 110, 150, 255};
const Color GRID_LINE  = {40, 50, 70, 255};
const Color TEXT_COLOR = {230, 235, 245, 255};
const Color ACCENT     = {90, 200, 255, 255};

// ---------- Text data ----------
std::string artTitle    = "COZY HOME";
std::string artTheme    = "Theme: Home Sweet Home Pixel Gallery (16x16 Color-by-Number)";
std::string studentLine = "Student: Hamza Naeem  |  Roll No: 250201080  |  Section: BSCS-07A";
std::string cardLabel   = "Card 001";

// 1D string array: one name per color code
std::string colorNames[NUM_COLORS] = {
    "Night Sky", "Outline Ink", "Roof Red", "Wall Cream",
    "Window Blue", "Door Brown", "Grass Green", "Sun Gold"
};

// ---------- 2D integer array: each number is a color code ----------
int artwork[GRID][GRID] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,7,7,0,0},
    {0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,2,2,1,0,0,0,0,0,0},
    {0,0,0,0,0,1,2,2,2,2,1,0,0,0,0,0},
    {0,0,0,0,1,2,2,2,2,2,2,1,0,0,0,0},
    {0,0,0,1,2,2,2,2,2,2,2,2,1,0,0,0},
    {0,0,1,1,1,1,1,1,1,1,1,1,1,1,0,0},
    {0,0,1,3,3,3,3,3,3,3,3,3,3,1,0,0},
    {0,0,1,3,4,4,3,3,3,3,4,4,3,1,0,0},
    {0,0,1,3,4,4,3,3,3,3,4,4,3,1,0,0},
    {0,0,1,3,3,3,3,5,5,3,3,3,3,1,0,0},
    {0,0,1,3,3,3,3,5,5,3,3,3,3,1,0,0},
    {0,0,1,1,1,1,1,1,1,1,1,1,1,1,0,0},
    {6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

// ---------- Switch-based color mapper ----------
Color getColor(int code) {
    switch (code) {
        case 0: return Color{18, 24, 40, 255};    // night sky
        case 1: return Color{20, 20, 28, 255};    // outline ink
        case 2: return Color{220, 50, 60, 255};   // roof red
        case 3: return Color{240, 220, 180, 255}; // wall cream
        case 4: return Color{90, 180, 255, 255};  // window blue
        case 5: return Color{120, 80, 50, 255};   // door brown
        case 6: return Color{70, 180, 80, 255};   // grass green
        case 7: return Color{255, 210, 60, 255};  // sun gold
        default: return MAGENTA;                  // error color
    }
}

// ---------- Helper: filled box with a 2-pixel border ----------
void drawBox(int x, int y, int w, int h, Color fill, Color edge) {
    DrawRectangle(x, y, w, h, fill);
    DrawRectangleLines(x, y, w, h, edge);
    DrawRectangleLines(x + 1, y + 1, w - 2, h - 2, edge);
}

// ---------- Dynamic counting: scan the 2D array ----------
void countPixels(int grid[GRID][GRID], int counts[NUM_COLORS]) {
    for (int i = 0; i < NUM_COLORS; i++) {
        counts[i] = 0;
    }
    for (int r = 0; r < GRID; r++) {
        for (int c = 0; c < GRID; c++) {
            counts[grid[r][c]]++;
        }
    }
}

int countColorsUsed(int counts[NUM_COLORS]) {
    int used = 0;
    for (int i = 0; i < NUM_COLORS; i++) {
        if (counts[i] > 0) used++;
    }
    return used;
}

// ---------- Box 1: Outer frame ----------
void drawFrame() {
    DrawRectangleLines(10, 10, SCREEN_W - 20, SCREEN_H - 20, EDGE);
    DrawRectangleLines(11, 11, SCREEN_W - 22, SCREEN_H - 22, EDGE);
}

// ---------- Box 2: Header (top) ----------
void drawHeader() {
    drawBox(30, 30, 900, 90, PANEL, EDGE);
    DrawText(artTitle.c_str(), 50, 45, 32, TEXT_COLOR);
    DrawText(artTheme.c_str(), 50, 88, 18, ACCENT);
}

// ---------- Box 3: Pixel art canvas (left) ----------
void drawCanvas(int grid[GRID][GRID]) {
    drawBox(30, 140, 500, 470, PANEL, EDGE);
    DrawText("16x16 PIXEL ART CANVAS", 50, 158, 18, ACCENT);

    int startX = 30 + (500 - GRID * CELL) / 2;
    int startY = 140 + 60;

    for (int r = 0; r < GRID; r++) {
        for (int c = 0; c < GRID; c++) {
            int x = startX + c * CELL;
            int y = startY + r * CELL;
            DrawRectangle(x, y, CELL, CELL, getColor(grid[r][c]));
            DrawRectangleLines(x, y, CELL, CELL, GRID_LINE);
        }
    }
}

// ---------- Box 4: Color legend and stats (right) ----------
void drawLegend(int counts[NUM_COLORS], int totalCells, int artPixels, int colorsUsed) {
    drawBox(550, 140, 380, 470, PANEL, EDGE);
    DrawText("COLOR LEGEND", 570, 158, 20, TEXT_COLOR);
    DrawLine(570, 186, 910, 186, EDGE);

    for (int i = 0; i < NUM_COLORS; i++) {
        int y = 200 + i * 34;

        DrawRectangle(570, y, 22, 22, getColor(i));
        DrawRectangleLines(570, y, 22, 22, TEXT_COLOR);

        std::string label = std::to_string(i) + " - " + colorNames[i];
        DrawText(label.c_str(), 604, y + 3, 18, TEXT_COLOR);

        std::string px = std::to_string(counts[i]) + " px";
        int pxW = MeasureText(px.c_str(), 18);
        DrawText(px.c_str(), 910 - pxW, y + 3, 18, ACCENT);
    }

    DrawLine(570, 478, 910, 478, EDGE);
    std::string s1 = "Total Grid Cells: " + std::to_string(totalCells);
    std::string s2 = "Artwork Pixels: " + std::to_string(artPixels);
    std::string s3 = "Colors Used: " + std::to_string(colorsUsed) + " (Codes 0-7)";
    DrawText(s1.c_str(), 570, 490, 18, TEXT_COLOR);
    DrawText(s2.c_str(), 570, 516, 18, TEXT_COLOR);
    DrawText(s3.c_str(), 570, 542, 18, TEXT_COLOR);
}

// ---------- Box 5: Footer (bottom) ----------
void drawFooter() {
    drawBox(30, 630, 900, 60, PANEL, EDGE);
    DrawText(studentLine.c_str(), 50, 648, 18, TEXT_COLOR);
    int w = MeasureText(cardLabel.c_str(), 18);
    DrawText(cardLabel.c_str(), 910 - w, 648, 18, ACCENT);
}

// ---------- Main ----------
int main() {
    InitWindow(SCREEN_W, SCREEN_H, "PF-GUI Pixel Art Gallery Card");
    SetTargetFPS(60);

    int counts[NUM_COLORS];
    countPixels(artwork, counts);
    int totalCells = GRID * GRID;
    int artPixels  = totalCells - counts[0];
    int colorsUsed = countColorsUsed(counts);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BG_COLOR);

        drawFrame();
        drawHeader();
        drawCanvas(artwork);
        drawLegend(counts, totalCells, artPixels, colorsUsed);
        drawFooter();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}