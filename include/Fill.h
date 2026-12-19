#pragma once
#include "Grid.h"

void fillArea(Grid& grid, Point seed, bool eightConnected);
void fillAreaScanline(Grid& grid, const std::vector<Point>& vertices);
