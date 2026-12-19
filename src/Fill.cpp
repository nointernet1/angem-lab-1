#include "Fill.h"
#include <algorithm>
#include <cmath>
#include <stack>

void fillArea(Grid& grid, Point seed, bool eightConnected) {

    // Затравка должна находиться внутри сетки и указывать на пустую ячейку.
    if (!isValidPoint(seed) ||
        grid.cells[seed.y][seed.x] != EMPTY_PIXEL) {
        return;
    }

    std::stack<Point> points;

    // Сразу помечаем затравку, чтобы она не добавлялась повторно.
    grid.cells[seed.y][seed.x] = FILL_PIXEL;
    points.push(seed);

    while (!points.empty()) {

        Point current = points.top();
        points.pop();

        // Перечисляем все восемь возможных соседей текущей клетки.
        Point neighbors[8] = {
            {current.x,     current.y + 1},
            {current.x,     current.y - 1},
            {current.x - 1, current.y},
            {current.x + 1, current.y},
            {current.x - 1, current.y + 1},
            {current.x + 1, current.y + 1},
            {current.x - 1, current.y - 1},
            {current.x + 1, current.y - 1}
        };

        // При 4-связности проверяем только четыре соседние клетки.
        // При 8-связности учитываем также диагональные клетки.
        int neighborCount = eightConnected ? 8 : 4;

        for (int i = 0; i < neighborCount; i++) {

            Point neighbor = neighbors[i];

            if (isValidPoint(neighbor) &&
                grid.cells[neighbor.y][neighbor.x] == EMPTY_PIXEL) {

                // Помечаем клетку до добавления в стек,
                // чтобы исключить её повторное добавление.
                grid.cells[neighbor.y][neighbor.x] = FILL_PIXEL;

                points.push(neighbor);
            }
        }
    }
}

void fillAreaScanline(Grid& grid, const std::vector<Point>& vertices) {

    if (vertices.size() < MIN_VERTICES) {
        return;
    }
    int minY = vertices[0].y;
    int maxY = vertices[0].y;

    // Находим вертикальные границы многоугольника,
    // чтобы не проверять строки за его пределами.
    for (const Point& vertex : vertices) {

        if (vertex.y < minY) {
            minY = vertex.y;
        }

        if (vertex.y > maxY) {
            maxY = vertex.y;
        }
    }

    // Обрабатываем строки снизу вверх.
    for (int y = minY; y < maxY; y++) {

        std::vector<double> intersections; // Координаты пересечений тек строки с ребрами.

        // Проверяем каждое ребро многоугольника.
        for (std::size_t i = 0; i < vertices.size(); i++) {

            Point first = vertices[i];
            Point second = vertices[(i + 1) % vertices.size()];

            // Горизонтальные рёбра не дают отдельного пересечения.
            if (first.y == second.y) {
                continue;
            }

            int lowerY = std::min(first.y, second.y);
            int upperY = std::max(first.y, second.y);

            // Используем полуинтервал [lowerY, upperY),
            // чтобы вершины не учитывались дважды.
            if (y >= lowerY && y < upperY) {

                double x = first.x +
                    static_cast<double>(y - first.y) *
                    (second.x - first.x) /
                    (second.y - first.y);

                intersections.push_back(x);
            }
        }

        // Упорядочиваем пересечения слева направо.
        std::sort(intersections.begin(), intersections.end());

        // Закрашиваем промежутки между парами пересечений.
        for (std::size_t i = 0; i + 1 < intersections.size(); i += 2) {

            int startX = static_cast<int>(std::ceil(intersections[i]));
            int endX = static_cast<int>(std::floor(intersections[i + 1]));

            for (int x = startX; x <= endX; x++) {

                Point pixel = {x, y};

                if (isValidPoint(pixel) &&
                    grid.cells[y][x] == EMPTY_PIXEL) {

                    grid.cells[y][x] = FILL_PIXEL;
                }
            }
        }
    }
}
