#pragma once
#include "Grid.h"

bool isConvexPolygon(const std::vector<Point>& vertices);
void drawPolygon(Grid& grid, const std::vector<Point>& vertices);
