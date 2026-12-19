#include "Input.h"
#include <iostream>
#include <limits>
#include <stdexcept>

Point readPoint() {

    Point point;

    // Повторяем ввод, пока пользователь не укажет допустимые координаты.
    while (true) {

        std::cout << "Введите X и Y: ";

        if (!(std::cin >> point.x >> point.y)) {

            // После ошибки восстанавливаем поток, иначе повторный ввод невозможен.
            if (std::cin.eof()) {
                throw std::runtime_error("Ввод завершён.");
            }
            std::cin.clear();

            // Удаляем некорректную строку, чтобы она не мешала следующей попытке.
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout << "Ошибка: введите целые координаты.\n";

            continue;
        }

        if (isValidPoint(point)) {
            return point;
        }

        std::cout << "Ошибка: точка находится за пределами сетки.\n";
    }
}

std::vector<Point> readPolygon() {

    int vertexCount;

    // Число вершин ограничено требованиями лабораторной.
    while (true) {

        std::cout << "Введите количество вершин (от " << MIN_VERTICES
                  << " до " << MAX_VERTICES << "): ";

        if (std::cin >> vertexCount &&
            vertexCount >= MIN_VERTICES && vertexCount <= MAX_VERTICES) {
            break;
        }

        if (std::cin.eof()) {
            throw std::runtime_error("Ввод завершён.");
        }
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Ошибка: количество вершин должно быть от " << MIN_VERTICES
                  << " до " << MAX_VERTICES << ".\n";
    }

    std::vector<Point> vertices;

    for (int i = 0; i < vertexCount; i++) {

        std::cout << "Вершина " << i + 1 << ":\n";

        Point point = readPoint();

        vertices.push_back(point);
    }

    return vertices;
}
