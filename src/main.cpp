#include "raylib.h"
#include <string>

int main() {
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib_learn - Welcome");
    SetTargetFPS(60);

    bool darkTheme = true;

    while (!WindowShouldClose()) {
        // --- Обновление логики ---
        if (IsKeyPressed(KEY_SPACE)) {
            darkTheme = !darkTheme;
        }

        const Color bgColor = darkTheme ? Color{24, 24, 32, 255} : RAYWHITE;
        const Color titleColor = darkTheme ? SKYBLUE : DARKBLUE;
        const Color textColor = darkTheme ? LIGHTGRAY : DARKGRAY;

        const std::string title = "Welcome to raylib!";
        const std::string hint = "Press [SPACE] to switch theme or [ESC] to exit";

        // --- Отрисовка ---
        BeginDrawing();
        ClearBackground(bgColor);

        // Центрируем заголовок по горизонтали
        int titleSize = 40;
        int titleWidth = MeasureText(title.c_str(), titleSize);
        DrawText(title.c_str(), (screenWidth - titleWidth) / 2, screenHeight / 2 - 40, titleSize, titleColor);

        // Центрируем подсказку
        int hintSize = 20;
        int hintWidth = MeasureText(hint.c_str(), hintSize);
        DrawText(hint.c_str(), (screenWidth - hintWidth) / 2, screenHeight / 2 + 20, hintSize, textColor);

        // Встроенный счётчик кадров в левом верхнем углу
        DrawFPS(15, 15);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
