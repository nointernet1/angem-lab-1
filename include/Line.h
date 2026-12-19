#pragma once
#include "Grid.h"

int getOctant(const Point& startPoint, const Point& endPoint);
void drawLine(Grid& grid, Point startPoint, Point endPoint);
void drawLineDDA(Grid& grid, Point startPoint, Point endPoint);
