#pragma once
#include <vector>
#include "Constants.h"

struct Point {
    int x;
    int y;
};

struct Grid {
    std::vector<std::vector<char>> cells;
    Grid();
};

void printGrid(const Grid& grid);
bool isValidPoint(const Point& point);
