#include "Statistics.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

// Считаем количество ячеек с указанным символом.
int countPixels(const Grid& grid, char pixelType) {

    int pixelCount = 0;

    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int column = 0; column < GRID_WIDTH; column++) {

            if (grid.cells[row][column] == pixelType) {
                pixelCount++;
            }
        }
    }

    return pixelCount;
}


// Вычисляем геометрическую длину отрезка.
double calculateLineLength(Point startPoint, Point endPoint) {

    int deltaX = endPoint.x - startPoint.x;
    int deltaY = endPoint.y - startPoint.y;

    return std::sqrt(
        static_cast<double>(deltaX * deltaX + deltaY * deltaY)
    );
}


// Количество шагов, необходимых для растеризации отрезка.
int calculateLineSteps(Point startPoint, Point endPoint) {

    int deltaX = std::abs(endPoint.x - startPoint.x);
    int deltaY = std::abs(endPoint.y - startPoint.y);

    return std::max(deltaX, deltaY);
}


// Выводим результаты построения и заливки.
void printResults(const Grid& grid) {

    int linePixels = countPixels(grid, LINE_PIXEL);
    int fillPixels = countPixels(grid, FILL_PIXEL);

    std::cout << "\n========== Результаты ==========\n";

    std::cout << "Пикселей границы: " << linePixels << '\n';
    std::cout << "Пикселей заливки: " << fillPixels << '\n';
    std::cout << "Всего закрашенных пикселей: "
              << linePixels + fillPixels << '\n';

    std::cout << "================================\n";
}


// Выводим характеристики отрезка для сравнения алгоритмов.
void printLineStatistics(Point startPoint, Point endPoint) {

    double lineLength = calculateLineLength(startPoint, endPoint);

    int steps = calculateLineSteps(startPoint, endPoint);

    std::cout << "\nХарактеристики отрезка:\n";

    std::cout << "Длина: " << lineLength << '\n';

    std::cout << "Шагов Брезенхэма: " << steps << '\n';

    std::cout << "Шагов DDA: " << steps << '\n';
}
