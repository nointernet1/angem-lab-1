#include "Line.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <utility>

int getOctant(const Point& startPoint,
              const Point& endPoint) {

    int deltaX = endPoint.x - startPoint.x;
    int deltaY = endPoint.y - startPoint.y;

    int absDeltaX = std::abs(deltaX);
    int absDeltaY = std::abs(deltaY);

    // Совпадающие точки не образуют отрезок с определённой октантой.
    if (deltaX == 0 && deltaY == 0) {
        return 0;
    }

    if (deltaX >= 0 && deltaY >= 0) {
        return (absDeltaX >= absDeltaY) ? 1 : 2;
    }

    if (deltaX < 0 && deltaY >= 0) {
        return (absDeltaY > absDeltaX) ? 3 : 4;
    }

    if (deltaX < 0 && deltaY < 0) {
        return (absDeltaX >= absDeltaY) ? 5 : 6;
    }

    return (absDeltaY > absDeltaX) ? 7 : 8;
}


void drawLine(Grid& grid,
              Point startPoint,
              Point endPoint) {

    // Для совпадающих точек достаточно закрасить один пиксель.
    if (startPoint.x == endPoint.x &&
        startPoint.y == endPoint.y) {

        grid.cells[startPoint.y][startPoint.x] = LINE_PIXEL;
        return;
    }
    // На сколько клеток отрезок смещается по горизонтали и вертикали, независимо от направления движения.
    int deltaX = std::abs(endPoint.x - startPoint.x);
    int deltaY = std::abs(endPoint.y - startPoint.y);


    // Если отрезок круче 45 градусов, меняем координаты местами,
    // чтобы ведущей координатой всегда стала X.
    bool steep = deltaY > deltaX;

    if (steep) {
        std::swap(startPoint.x, startPoint.y);
        std::swap(endPoint.x, endPoint.y);
    }

    // Упорядочиваем точки, чтобы обход всегда шёл по возрастанию X.
    if (startPoint.x > endPoint.x) {
        std::swap(startPoint, endPoint);
    }

    deltaX = endPoint.x - startPoint.x;
    deltaY = std::abs(endPoint.y - startPoint.y);

    // Знак определяет направление движения по Y.
    int yStep = (startPoint.y < endPoint.y) ? 1 : -1;

    // Начальное значение параметра решения Брезенхэма.
    int error = 2 * deltaY - deltaX;

    int currentY = startPoint.y;

    for (int currentX = startPoint.x;
         currentX <= endPoint.x;
         currentX++) {

        // Возвращаем координаты к исходному порядку,
        // если перед этим меняли X и Y местами.
        if (steep) {
            grid.cells[currentX][currentY] = LINE_PIXEL;
        } else {
            grid.cells[currentY][currentX] = LINE_PIXEL;
        }

        // Если ошибка неотрицательная, выбираем диагональный шаг.
        if (error >= 0) {
            currentY += yStep;
            error -= 2 * deltaX;
        }

        // Учитываем продвижение по ведущей координате.
        error += 2 * deltaY;
    }
}

void drawLineDDA(Grid& grid,
                 Point startPoint,
                 Point endPoint) {

    int deltaX = endPoint.x - startPoint.x;
    int deltaY = endPoint.y - startPoint.y;

    // Совпадающие точки не требуют дополнительных шагов.
    if (deltaX == 0 && deltaY == 0) {
        grid.cells[startPoint.y][startPoint.x] = LINE_PIXEL;
        return;
    }

    int steps = std::max(std::abs(deltaX), std::abs(deltaY));

    // приращения координат
    double xIncrement = static_cast<double>(deltaX) / steps;
    double yIncrement = static_cast<double>(deltaY) / steps;

    double currentX = startPoint.x;
    double currentY = startPoint.y;

    for (int step = 0; step <= steps; step++) {

        int pixelX = static_cast<int>(std::round(currentX));
        int pixelY = static_cast<int>(std::round(currentY));

        if (isValidPoint({pixelX, pixelY})) {
            grid.cells[pixelY][pixelX] = LINE_PIXEL;
        }

        currentX += xIncrement;
        currentY += yIncrement;
    }
}
