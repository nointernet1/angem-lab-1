#include "Tests.h"
#include "Grid.h"
#include "Line.h"
#include "Polygon.h"
#include "Fill.h"
#include "Statistics.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

namespace {
    void check(bool condition, const char* name, int& passed, int& total) {
        ++total;
        if (condition) {
            ++passed;
        }
        std::cout << (condition ? "[OK] " : "[FAIL] ") << name << '\n';
    }

    bool hasPixels(const Grid& grid, const std::vector<Point>& expected) {
        if (countPixels(grid, LINE_PIXEL) != static_cast<int>(expected.size())) {
            return false;
        }
        for (const Point& point : expected) {
            if (grid.cells[point.y][point.x] != LINE_PIXEL) {
                return false;
            }
        }
        return true;
    }

    bool testOctants() {
        Point start{20, 10};
        std::vector<Point> ends{
            {25, 12}, {22, 15}, {18, 15}, {15, 12},
            {15, 8}, {18, 5}, {22, 5}, {25, 8}
        };
        for (std::size_t i = 0; i < ends.size(); ++i) {
            Grid forward, backward, dda;
            drawLine(forward, start, ends[i]);
            drawLine(backward, ends[i], start);
            drawLineDDA(dda, start, ends[i]);
            if (getOctant(start, ends[i]) != static_cast<int>(i) + 1 ||
                forward.cells != backward.cells ||
                forward.cells != dda.cells ||
                countPixels(forward, LINE_PIXEL) != 6 ||
                forward.cells[start.y][start.x] != LINE_PIXEL ||
                forward.cells[ends[i].y][ends[i].x] != LINE_PIXEL) {
                return false;
            }
        }
        return true;
    }
}

void runAllTests() {
    int passed = 0;
    int total = 0;

    Grid first;
    drawLine(first, {0, 0}, {5, 2});
    check(hasPixels(first, {{0,0},{1,0},{2,1},{3,1},{4,2},{5,2}}),
          "Отрезок (0,0)-(5,2)", passed, total);

    Grid negative;
    drawLine(negative, {0, 2}, {5, 0});
    check(hasPixels(negative, {{0,2},{1,2},{2,1},{3,1},{4,0},{5,0}}),
          "Отрицательный наклон", passed, total);

    Grid vertical;
    drawLine(vertical, {3,0}, {3,5});
    check(hasPixels(vertical, {{3,0},{3,1},{3,2},{3,3},{3,4},{3,5}}),
          "Вертикальный отрезок", passed, total);

    Grid horizontal;
    drawLine(horizontal, {0,3}, {5,3});
    check(hasPixels(horizontal, {{0,3},{1,3},{2,3},{3,3},{4,3},{5,3}}),
          "Горизонтальный отрезок", passed, total);

    Grid diagonal;
    drawLine(diagonal, {5,0}, {0,5});
    check(hasPixels(diagonal, {{5,0},{4,1},{3,2},{2,3},{1,4},{0,5}}),
          "Диагональ", passed, total);

    check(testOctants(), "Все 8 октантов, обратный обход и DDA", passed, total);

    Grid pointB, pointD;
    drawLine(pointB, {5,5}, {5,5});
    drawLineDDA(pointD, {5,5}, {5,5});
    check(hasPixels(pointB, {{5,5}}) && pointB.cells == pointD.cells &&
          getOctant({5,5},{5,5}) == 0, "Совпадающие точки", passed, total);

    Grid tieB, tieD;
    drawLine(tieB, {0,2}, {4,0});
    drawLineDDA(tieD, {0,2}, {4,0});
    check(countPixels(tieB, LINE_PIXEL) == 5 &&
          countPixels(tieD, LINE_PIXEL) == 5 &&
          tieB.cells[1][1] == LINE_PIXEL && tieD.cells[2][1] == LINE_PIXEL &&
          tieB.cells != tieD.cells, "DDA и Брезенхэм: выбор при равных расстояниях", passed, total);

    check(calculateLineSteps({0,0},{5,2}) == 5 &&
          std::abs(calculateLineLength({0,0},{5,2}) - std::sqrt(29.0)) < 1e-9,
          "Длина и количество шагов", passed, total);

    check(!isValidPoint({-1,0}) && !isValidPoint({GRID_WIDTH,0}) &&
          !isValidPoint({0,GRID_HEIGHT}) && isValidPoint({GRID_WIDTH-1,GRID_HEIGHT-1}),
          "Проверка границ сетки", passed, total);

    std::vector<Point> square{{2,2},{6,2},{6,6},{2,6}};
    check(isConvexPolygon(square) &&
          !isConvexPolygon({{0,0},{6,0},{3,2},{6,6},{0,6}}) &&
          !isConvexPolygon({{0,0},{6,6},{6,0},{0,6}}),
          "Проверка выпуклости", passed, total);

    Grid flood4, flood8, scanline;
    drawPolygon(flood4, square);
    flood8 = flood4;
    scanline = flood4;
    fillArea(flood4, {4,4}, false);
    fillArea(flood8, {4,4}, true);
    fillAreaScanline(scanline, square);
    check(countPixels(flood4, LINE_PIXEL) == 16 &&
          countPixels(flood4, FILL_PIXEL) == 9 &&
          flood4.cells == flood8.cells && flood4.cells == scanline.cells,
          "Квадрат: все заливки совпадают", passed, total);

    std::vector<Point> triangle{{1,1},{8,1},{4,6}};
    Grid triangleFlood, triangleScanline;
    drawPolygon(triangleFlood, triangle);
    triangleScanline = triangleFlood;
    fillArea(triangleFlood, {4,3}, false);
    fillAreaScanline(triangleScanline, triangle);
    check(triangleFlood.cells[3][4] == FILL_PIXEL &&
          triangleFlood.cells[0][0] == EMPTY_PIXEL &&
          triangleScanline.cells[3][4] == FILL_PIXEL &&
          triangleScanline.cells[0][0] == EMPTY_PIXEL &&
          countPixels(triangleFlood, FILL_PIXEL) == countPixels(triangleScanline, FILL_PIXEL),
          "Треугольник: заливка внутри", passed, total);

    Grid diamond4, diamond8;
    drawPolygon(diamond4, {{10,3},{14,7},{10,11},{6,7}});
    diamond8 = diamond4;
    fillArea(diamond4, {10,7}, false);
    fillArea(diamond8, {10,7}, true);
    check(countPixels(diamond4, FILL_PIXEL) == 25 &&
          diamond4.cells[0][0] == EMPTY_PIXEL &&
          diamond8.cells[0][0] == FILL_PIXEL &&
          countPixels(diamond8, FILL_PIXEL) == GRID_WIDTH * GRID_HEIGHT - 16,
          "Диагональная граница: протечка при 8-связности", passed, total);

    Grid invalid = flood4;
    fillArea(invalid, {2,2}, false);
    fillArea(invalid, {4,4}, false);
    fillArea(invalid, {-1,0}, false);
    check(invalid.cells == flood4.cells, "Затравка на границе или уже залита", passed, total);

    std::cout << "\nТестов пройдено: " << passed << " из " << total << '\n';
    std::cout << "Квадрат: граница = " << countPixels(flood4, LINE_PIXEL)
              << ", заливка = " << countPixels(flood4, FILL_PIXEL) << '\n';
    std::cout << "Треугольник: Flood Fill = " << countPixels(triangleFlood, FILL_PIXEL)
              << ", Scanline = " << countPixels(triangleScanline, FILL_PIXEL) << '\n';
    std::cout << "Ромб: 4-связность = " << countPixels(diamond4, FILL_PIXEL)
              << ", 8-связность = " << countPixels(diamond8, FILL_PIXEL) << '\n';
}
