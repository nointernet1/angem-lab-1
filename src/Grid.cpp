#include "Grid.h"
#include <iostream>

Grid::Grid() {
    cells = std::vector<std::vector<char>>(
        GRID_HEIGHT,
        std::vector<char>(GRID_WIDTH, EMPTY_PIXEL)
    );
}

void printGrid(const Grid& grid) {

    // Обратный порядок строк сохраняет направление математической оси Y вверх.
    for (int row = GRID_HEIGHT - 1; row >= 0; row--) {

        for (int column = 0; column < GRID_WIDTH; column++) {
            std::cout << grid.cells[row][column] << ' ';
        }

        std::cout << '\n';
    }
}

bool isValidPoint(const Point& point) {

    // Проверка исключает обращение за пределы двумерного массива.
    return point.x >= 0 &&
           point.x < GRID_WIDTH &&
           point.y >= 0 &&
           point.y < GRID_HEIGHT;
}
