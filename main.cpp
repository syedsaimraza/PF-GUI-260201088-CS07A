#include "raylib.h"
#include <string>

using namespace std;

const int GRID_SIZE = 24;
const int NUM_COLORS = 9;

// Maps color codes 0..8 to Raylib colors
Color GetPaletteColor(int code) {
    switch (code) {
        case 0: return Color{10, 18, 34, 255};    // Midnight Sky
        case 1: return Color{255, 214, 70, 255};  // Star Gold
        case 2: return Color{242, 247, 255, 255}; // Snow White
        case 3: return Color{82, 196, 112, 255};  // Pine Highlight
        case 4: return Color{32, 132, 68, 255};   // Forest Green
        case 5: return Color{17, 78, 44, 255};    // Deep Shadow Green
        case 6: return Color{128, 76, 42, 255};   // Bark Brown
        case 7: return Color{76, 42, 22, 255};    // Dark Wood
        case 8: return Color{130, 195, 235, 255}; // Frost Blue
        default: return MAGENTA;
    }
}

// Scans the 2D grid dynamically and counts pixels for each color code
void CountGridPixels(int grid[GRID_SIZE][GRID_SIZE], int counts[NUM_COLORS]) {
    for (int c = 0; c < NUM_COLORS; c++) {
        counts[c] = 0;
    }

    for (int r = 0; r < GRID_SIZE; r++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            int code = grid[r][col];
            if (code >= 0 && code < NUM_COLORS) {
                counts[code]++;
            }
        }
    }
}

int main() {
    int screenWidth = 1280;
    int screenHeight = 800;

    string titleText = "WINTER PINE TREE";
    string themeText = "Alpine Pixel Gallery (24x24 Color-by-Number)";
    string studentName = "Syed Saim Raza";
    string rollNo = "260201088";
    string sectionName = "CS 07-A";
    string cardLabel = "Card #01";

    string colorNames[NUM_COLORS] = {
        "Midnight Sky",
        "Star Gold",
        "Snow White",
        "Pine Highlight",
        "Forest Green",
        "Deep Shadow Green",
        "Bark Brown",
        "Dark Wood",
        "Frost Blue"
    };

    // 24x24 original winter pine tree grid (codes 0..8 all used)
    int grid[GRID_SIZE][GRID_SIZE] = {
        {0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,2,3,3,4,2,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,2,3,3,4,4,5,2,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,4,4,5,5,5,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,2,3,3,3,4,4,4,5,5,2,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,2,3,3,4,4,4,5,5,5,5,5,2,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,4,4,4,5,5,5,5,5,5,5,0,0,0,0,0,0,0,0},
        {0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0},
        {0,0,0,2,3,3,3,3,4,4,4,4,5,5,5,5,5,2,0,0,0,0,0,0},
        {0,0,2,3,3,3,4,4,4,5,5,5,5,5,5,5,5,5,2,0,0,0,0,0},
        {0,0,0,4,4,4,4,5,5,5,5,5,5,5,5,5,5,5,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,6,6,7,7,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,6,6,7,7,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,6,6,7,7,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,2,6,6,7,7,2,0,0,0,0,0,0,0,0,0,0},
        {2,2,2,2,2,2,8,2,2,2,2,2,2,2,2,8,2,2,2,2,2,2,2,2},
        {8,2,8,2,2,8,2,2,8,2,2,8,2,2,8,2,2,8,2,2,8,2,8,2},
        {2,8,2,2,8,2,2,8,2,2,8,2,2,8,2,2,8,2,2,8,2,2,2,8},
        {8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8}
    };

    int colorCounts[NUM_COLORS];
    CountGridPixels(grid, colorCounts);

    int totalCells = GRID_SIZE * GRID_SIZE;
    int artworkPixels = totalCells - colorCounts[0];
    int colorsUsed = 0;
    for (int c = 0; c < NUM_COLORS; c++) {
        if (colorCounts[c] > 0) {
            colorsUsed++;
        }
    }

    InitWindow(screenWidth, screenHeight, "PF GUI Assignment - Pixel Art, A Pine Tree");
    SetTargetFPS(60);

    // Canvas grid setup (24x24 cells of 20px = 480x480 inside left box x=36..656, y=137..687)
    int cellSize = 20;
    int gridStartX = 36 + (620 - GRID_SIZE * cellSize) / 2;
    int gridStartY = 185;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{18, 30, 8, 255});

        // 1. Outer Frame & Margins
        DrawRectangleLines(20, 20, 1240, 760, LIGHTGRAY);

        // 2. Header Box (Top)
        DrawRectangle(36, 36, 1208, 85, Color{24, 34, 48, 255});
        DrawRectangleLines(36, 36, 1208, 85, SKYBLUE);
        DrawText(titleText.c_str(), 54, 48, 28, WHITE);
        DrawText(themeText.c_str(), 54, 84, 28, SKYBLUE);

        // 3. Pixel Art Canvas Box (Left)
        DrawRectangle(36, 137, 620, 550, Color{255, 105, 180, 255});
        DrawRectangleLines(36, 137, 620, 550, GRAY);
        DrawText("24x24 PIXEL ART CANVAS", 54, 150, 20, LIGHTGRAY);

        for (int r = 0; r < GRID_SIZE; r++) {
            for (int col = 0; col < GRID_SIZE; col++) {
                int x = gridStartX + col * cellSize;
                int y = gridStartY + r * cellSize;
                Color pxColor = GetPaletteColor(grid[r][col]);
                DrawRectangle(x, y, cellSize, cellSize, pxColor);
                DrawRectangleLines(x, y, cellSize, cellSize, Color{45, 58, 76, 255});
            }
        }

        // 4. Color Legend & Stats Box (Right)
        DrawRectangle(672, 137, 572, 550, Color{22, 30, 42, 255});
        DrawRectangleLines(672, 137, 572, 550, GRAY);
        DrawText("COLOR LEGEND & STATS", 690, 150, 20, LIGHTGRAY);

        int legendStartY = 188;
        int rowStep = 34;
        for (int c = 0; c < NUM_COLORS; c++) {
            int y = legendStartY + c * rowStep;
            DrawRectangle(694, y, 22, 22, GetPaletteColor(c));
            DrawRectangleLines(694, y, 22, 22, WHITE);

            string label = to_string(c) + " - " + colorNames[c];
            DrawText(label.c_str(), 728, y + 2, 18, LIGHTGRAY);

            string countStr = to_string(colorCounts[c]) + " px";
            DrawText(countStr.c_str(), 1135, y + 2, 18, SKYBLUE);
        }

        int statsY = legendStartY + NUM_COLORS * rowStep + 14;
        DrawLine(694, statsY - 8, 1222, statsY - 8, GRAY);
        DrawText(("Total Cells: " + to_string(totalCells)).c_str(), 694, statsY, 18, WHITE);
        DrawText(("Artwork Pixels (1-8): " + to_string(artworkPixels)).c_str(), 694, statsY + 28, 18, WHITE);
        DrawText(("Colors Used: " + to_string(colorsUsed) + " (Codes 0-8)").c_str(), 694, statsY + 56, 18, SKYBLUE);

        // 5. Footer Box (Bottom)
        DrawRectangle(36, 703, 1208, 57, Color{24, 34, 48, 255});
        DrawRectangleLines(36, 703, 1208, 57, GRAY);
        DrawText(("Student: " + studentName).c_str(), 54, 722, 18, LIGHTGRAY);
        DrawText(("Roll No: " + rollNo).c_str(), 430, 722, 18, LIGHTGRAY);
        DrawText(("Section: " + sectionName).c_str(), 710, 722, 18, LIGHTGRAY);
        DrawText(cardLabel.c_str(), 1120, 722, 18, SKYBLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
