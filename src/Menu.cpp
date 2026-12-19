#include "Menu.h"
#include "Grid.h"
#include "Input.h"
#include "Line.h"
#include "Polygon.h"
#include "Fill.h"
#include "Statistics.h"
#include "ImageWriter.h"
#include "Tests.h"
#include <iostream>
#include <limits>

void runMenu() {

    int choice;

    while (true) {

        std::cout << "\n====================================\n";
        std::cout << "       ГРАФИЧЕСКИЕ АЛГОРИТМЫ\n";
        std::cout << "====================================\n";

        std::cout << "1. Построить отрезок (Брезенхэм)\n";
        std::cout << "2. Построить отрезок (DDA)\n";
        std::cout << "3. Построить многоугольник\n";
        std::cout << "4. Многоугольник + Flood Fill (4-связность)\n";
        std::cout << "5. Многоугольник + Flood Fill (8-связность)\n";
        std::cout << "6. Многоугольник + Scanline Fill\n";
        std::cout << "7. Автоматические тесты\n";
        std::cout << "0. Выход\n";

        std::cout << "====================================\n";
        std::cout << "Ваш выбор: ";

        if (!(std::cin >> choice)) {

            if (std::cin.eof()) {
                break;
            }

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout << "Ошибка: введите номер пункта.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        // Запуск автоматических тестов.
        if (choice == 7) {
            runAllTests();
            continue;
        }

        if (choice < 1 || choice > 6) {
            std::cout << "Такого пункта нет.\n";
            continue;
        }

        Grid grid;

        // 1. Построение отрезка

        if (choice == 1 || choice == 2) {

            std::cout << "\nВведите начальную точку:\n";
            Point startPoint = readPoint();

            std::cout << "Введите конечную точку:\n";
            Point endPoint = readPoint();

            if (choice == 1) {

                drawLine(grid, startPoint, endPoint);

                std::cout << "\nИспользован алгоритм Брезенхэма.\n";

                std::cout << "Октант: "
                          << getOctant(startPoint, endPoint) << '\n';
            }
            else {

                drawLineDDA(grid, startPoint, endPoint);

                std::cout << "\nИспользован алгоритм DDA.\n";
            }

            printLineStatistics(startPoint, endPoint);
        }

        // 2. Построение и заливка многоугольника

        else {

            std::cout << "\nВведите вершины многоугольника:\n";

            std::vector<Point> vertices = readPolygon();

            if (!isConvexPolygon(vertices)) {

                std::cout << "\nОшибка: многоугольник должен быть выпуклым.\n";
                continue;
            }

            // Сначала строим границу многоугольника.
            drawPolygon(grid, vertices);

            // 3. Только построение многоугольника.
            if (choice == 3) {

                std::cout << "\nМногоугольник построен.\n";
            }

            // 4. Flood Fill с 4-связностью.
            else if (choice == 4) {

                std::cout << "\nВведите внутреннюю точку для заливки:\n";

                Point seed = readPoint();

                fillArea(grid, seed, false);

                std::cout << "\nВыполнена заливка Flood Fill (4-связность).\n";
            }

            // 5. Flood Fill с 8-связностью.
            else if (choice == 5) {

                std::cout << "\nВведите внутреннюю точку для заливки:\n";

                Point seed = readPoint();

                fillArea(grid, seed, true);

                std::cout << "\nВыполнена заливка Flood Fill (8-связность).\n";
            }

            // 6. Scanline Fill.
            else if (choice == 6) {

                fillAreaScanline(grid, vertices);

                std::cout << "\nВыполнена построчная заливка Scanline Fill.\n";
            }
        }

        // Вывод результатов

        std::cout << "\nРезультат:\n\n";

        printGrid(grid);

        printResults(grid);

        // Сохранение изображения

        char saveChoice;

        std::cout << "\nСохранить изображение в PGM? (y/n): ";

        if (!(std::cin >> saveChoice)) {
            if (std::cin.eof()) {
                break;
            }

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            continue;
        }

        if (saveChoice == 'y' || saveChoice == 'Y') {

            if (saveGridToPGM(grid, "output/result.pgm")) {
                std::cout << "Изображение сохранено в output/result.pgm\n";
            }
            else {
                std::cout << "Ошибка сохранения изображения.\n";
            }
        }

        std::cout << "\nВозвращаемся в главное меню...\n";
    }

    std::cout << "\nПрограмма завершена.\n";

}
