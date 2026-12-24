#include "raylib.h"
#include <vector>
#include <algorithm>
#include <cmath>

struct Point2D {
    double x;
    double y;
};

int main() {
    InitWindow(900, 550, "raylib - Graph Plotter");
    SetTargetFPS(60);

    // Пример данных: зашумлённые точки и теоретическая кривая y = 0.5 * x^2
    std::vector<Point2D> samples = {
        {0.5, 0.2}, {1.0, 0.45}, {1.5, 1.3}, {2.0, 1.9},
        {2.5, 3.3}, {3.0, 4.4},  {3.5, 6.2}, {4.0, 7.8}
    };

    const Rectangle plotArea = {80, 50, 760, 430};
    const double xMin = 0.0, xMax = 4.5;
    const double yMin = 0.0, yMax = 9.0;

    auto toScreen = [&](double x, double y) -> Vector2 {
        float sx = plotArea.x + static_cast<float>((x - xMin) / (xMax - xMin)) * plotArea.width;
        float sy = plotArea.y + plotArea.height - static_cast<float>((y - yMin) / (yMax - yMin)) * plotArea.height;
        return {sx, sy};
    };

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{20, 22, 28, 255});

        // 1. Рамка области графика и сетка
        DrawRectangleLinesEx(plotArea, 2.0f, GRAY);
        for (int i = 1; i <= 4; ++i) {
            float gx = plotArea.x + (plotArea.width / 5.0f) * i;
            float gy = plotArea.y + (plotArea.height / 5.0f) * i;
            DrawLine(static_cast<int>(gx), static_cast<int>(plotArea.y),
                     static_cast<int>(gx), static_cast<int>(plotArea.y + plotArea.height), Color{45, 48, 58, 255});
            DrawLine(static_cast<int>(plotArea.x), static_cast<int>(gy),
                     static_cast<int>(plotArea.x + plotArea.width), static_cast<int>(gy), Color{45, 48, 58, 255});
        }

        // 2. Отрисовка гладкой кривой зависимости y = 0.5 * x^2
        const int steps = 100;
        for (int i = 0; i < steps; ++i) {
            double x1 = xMin + (xMax - xMin) * i / steps;
            double x2 = xMin + (xMax - xMin) * (i + 1) / steps;
            Vector2 p1 = toScreen(x1, 0.5 * x1 * x1);
            Vector2 p2 = toScreen(x2, 0.5 * x2 * x2);
            DrawLineEx(p1, p2, 2.5f, SKYBLUE);
        }

        // 3. Отрисовка исходных точек + подсказка при наведении мыши
        Vector2 mouse = GetMousePosition();
        for (const auto& pt : samples) {
            Vector2 sp = toScreen(pt.x, pt.y);
            DrawCircleV(sp, 5.0f, ORANGE);

            if (CheckCollisionPointCircle(mouse, sp, 8.0f)) {
                DrawCircleLinesV(sp, 9.0f, YELLOW);
                DrawText(TextFormat("(%.2f; %.2f)", pt.x, pt.y),
                         static_cast<int>(sp.x) + 10, static_cast<int>(sp.y) - 20, 18, YELLOW);
            }
        }

        DrawText("Y", static_cast<int>(plotArea.x) - 25, static_cast<int>(plotArea.y), 20, LIGHTGRAY);
        DrawText("X", static_cast<int>(plotArea.x + plotArea.width) + 10,
                 static_cast<int>(plotArea.y + plotArea.height) - 10, 20, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
