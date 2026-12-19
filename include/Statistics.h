#pragma once
#include "Grid.h"

int countPixels(const Grid& grid, char pixelType);
double calculateLineLength(Point startPoint, Point endPoint);
int calculateLineSteps(Point startPoint, Point endPoint);
void printResults(const Grid& grid);
void printLineStatistics(Point startPoint, Point endPoint);
