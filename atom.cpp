#include "raylib.h"
#include <cmath>
#include <vector>

// Structure to represent an electron
struct Electron {
    int orbitRadius;
    float speed;
    float angle;
};

int main() {
    // 1. Initialize the Window
    const int screenWidth = 800;
    const int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "C++ Atom Simulation (Bohr Model)");
    SetTargetFPS(60);

    // Center of the screen
    Vector2 atomCenter = { (float)screenWidth / 2, (float)screenHeight / 2 };

    // 2. Define Electron Orbits (Bohr Model)
    // Lithium has 3 electrons: 2 in the first shell, 1 in the second.
    std::vector<Electron> electrons = {
        { 100, 0.05f, 0.0f },       // Shell 1, Electron 1
        { 100, 0.05f, PI },         // Shell 1, Electron 2 (opposite side)
        { 200, 0.02f, 0.5f }        // Shell 2, Electron 3 (slower speed further out)
    };

    // 3. Main Game Loop
    while (!WindowShouldClose()) {
        
        // --- Update Phase ---
        for (auto& e : electrons) {
            e.angle += e.speed; // Increment angle to create orbital motion
            if (e.angle > 2 * PI) {
                e.angle -= 2 * PI;
            }
        }

        // --- Draw Phase ---
        BeginDrawing();
        ClearBackground(BLACK);

        DrawText("Lithium Atom Simulation (Bohr Model)", 20, 20, 20, LIGHTGRAY);
        DrawText("Protons: 3 | Neutrons: 4 | Electrons: 3", 20, 50, 16, GRAY);

        // A. Draw Orbit Rings
        DrawCircleLines(atomCenter.x, atomCenter.y, 100, DARKGRAY);
        DrawCircleLines(atomCenter.x, atomCenter.y, 200, DARKGRAY);

        // B. Draw the Nucleus (Clustered Protons and Neutrons)
        // Red = Protons (+), Blue = Neutrons (neutral)
        DrawCircle(atomCenter.x, atomCenter.y, 15, RED);          // Proton 1
        DrawCircle(atomCenter.x - 12, atomCenter.y - 12, 14, BLUE); // Neutron 1
        DrawCircle(atomCenter.x + 12, atomCenter.y + 12, 15, RED);  // Proton 2
        DrawCircle(atomCenter.x + 14, atomCenter.y - 10, 14, BLUE); // Neutron 2
        DrawCircle(atomCenter.x - 14, atomCenter.y + 10, 15, RED);  // Proton 3
        DrawCircle(atomCenter.x, atomCenter.y - 18, 14, BLUE);     // Neutron 3
        DrawCircle(atomCenter.x, atomCenter.y + 18, 14, BLUE);     // Neutron 4

        // C. Draw Electrons
        for (const auto& e : electrons) {
            // Calculate X and Y positions using trigonometry: 
            // x = cx + r * cos(theta), y = cy + r * sin(theta)
            float electronX = atomCenter.x + e.orbitRadius * cos(e.angle);
            float electronY = atomCenter.y + e.orbitRadius * sin(e.angle);

            // Draw electron body (Green/Cyan)
            DrawCircle(electronX, electronY, 8, GREEN);
            // Draw a subtle glow effect
            DrawCircleLines(electronX, electronY, 12, LIME);
        }

        EndDrawing();
    }

    // 4. Clean up and close window
    CloseWindow();

    return 0;
}
