# Лабораторная работа № 1

## Растеризация отрезков и заливка замкнутых областей

Цель работы — реализовать алгоритмы построения отрезков и заливки многоугольников на растровой сетке. Работа выполнена на C++ без использования графических библиотек.

В программе используется сетка размером 40×20. Пустые клетки обозначаются символом `.`, граница — `#`, заливка — `*`. Ввод координат и выбор алгоритма осуществляются через консольное меню.

## Структура проекта

| Файл | Назначение |
| --- | --- |
| `main.cpp` | Запуск программы |
| `Constants.h` | Константы |
| `Grid.cpp` | Работа с сеткой |
| `Input.cpp` | Ввод точек и вершин |
| `Menu.cpp` | Главное меню |
| `Line.cpp` | Построение отрезков |
| `Polygon.cpp` | Построение многоугольников |
| `Fill.cpp` | Алгоритмы заливки |
| `Statistics.cpp` | Подсчёт пикселей, длины и шагов |
| `ImageWriter.cpp` | Сохранение изображения |
| `Tests.cpp` | Автоматические тесты |

Файлы с реализациями находятся в папке `src`, заголовочные файлы — в `include`.

## Реализация алгоритмов

### Алгоритм Брезенхэма

```cpp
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
```

### Алгоритм DDA

```cpp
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
```

### Построение многоугольника

Пользователь вводит от 3 до 8 вершин. После проверки выпуклости соседние вершины соединяются алгоритмом Брезенхэма.

```cpp
void drawPolygon(Grid& grid, const std::vector<Point>& vertices) {

    int vertexCount = static_cast<int>(vertices.size());

    for (int i = 0; i < vertexCount; i++) {

        // Следующая вершина определяется циклически,
        // чтобы последняя вершина соединялась с первой.
        int next = (i + 1) % vertexCount;

        drawLine(grid, vertices[i], vertices[next]);
    }
}
```

### Flood Fill

Заливка начинается с точки внутри контура. Для обхода соседних пустых клеток используется стек. Реализованы два варианта: с 4-связностью и 8-связностью.

```cpp
void fillArea(Grid& grid, Point seed, bool eightConnected) {

    // Затравка должна находиться внутри сетки и указывать на пустую ячейку.
    if (!isValidPoint(seed) ||
        grid.cells[seed.y][seed.x] != EMPTY_PIXEL) {
        return;
    }

    std::stack<Point> points;

    // Сразу помечаем затравку, чтобы она не добавлялась повторно.
    grid.cells[seed.y][seed.x] = FILL_PIXEL;
    points.push(seed);

    while (!points.empty()) {

        Point current = points.top();
        points.pop();

        // Перечисляем все восемь возможных соседей текущей клетки.
        Point neighbors[8] = {
            {current.x,     current.y + 1},
            {current.x,     current.y - 1},
            {current.x - 1, current.y},
            {current.x + 1, current.y},
            {current.x - 1, current.y + 1},
            {current.x + 1, current.y + 1},
            {current.x - 1, current.y - 1},
            {current.x + 1, current.y - 1}
        };

        // При 4-связности проверяем только четыре соседние клетки.
        // При 8-связности учитываем также диагональные клетки.
        int neighborCount = eightConnected ? 8 : 4;

        for (int i = 0; i < neighborCount; i++) {

            Point neighbor = neighbors[i];

            if (isValidPoint(neighbor) &&
                grid.cells[neighbor.y][neighbor.x] == EMPTY_PIXEL) {

                // Помечаем клетку до добавления в стек,
                // чтобы исключить её повторное добавление.
                grid.cells[neighbor.y][neighbor.x] = FILL_PIXEL;

                points.push(neighbor);
            }
        }
    }
}
```

При 8-связности возможна протечка через диагональную границу, поэтому для таких контуров используется 4-связная заливка.

### Scanline Fill

```cpp
void fillAreaScanline(Grid& grid, const std::vector<Point>& vertices) {

    if (vertices.size() < MIN_VERTICES) {
        return;
    }
    int minY = vertices[0].y;
    int maxY = vertices[0].y;

    // Находим вертикальные границы многоугольника,
    // чтобы не проверять строки за его пределами.
    for (const Point& vertex : vertices) {

        if (vertex.y < minY) {
            minY = vertex.y;
        }

        if (vertex.y > maxY) {
            maxY = vertex.y;
        }
    }

    // Обрабатываем строки снизу вверх.
    for (int y = minY; y < maxY; y++) {

        std::vector<double> intersections; // Координаты пересечений тек строки с ребрами.

        // Проверяем каждое ребро многоугольника.
        for (std::size_t i = 0; i < vertices.size(); i++) {

            Point first = vertices[i];
            Point second = vertices[(i + 1) % vertices.size()];

            // Горизонтальные рёбра не дают отдельного пересечения.
            if (first.y == second.y) {
                continue;
            }

            int lowerY = std::min(first.y, second.y);
            int upperY = std::max(first.y, second.y);

            // Используем полуинтервал [lowerY, upperY),
            // чтобы вершины не учитывались дважды.
            if (y >= lowerY && y < upperY) {

                double x = first.x +
                    static_cast<double>(y - first.y) *
                    (second.x - first.x) /
                    (second.y - first.y);

                intersections.push_back(x);
            }
        }

        // Упорядочиваем пересечения слева направо.
        std::sort(intersections.begin(), intersections.end());

        // Закрашиваем промежутки между парами пересечений.
        for (std::size_t i = 0; i + 1 < intersections.size(); i += 2) {

            int startX = static_cast<int>(std::ceil(intersections[i]));
            int endX = static_cast<int>(std::floor(intersections[i + 1]));

            for (int x = startX; x <= endX; x++) {

                Point pixel = {x, y};

                if (isValidPoint(pixel) &&
                    grid.cells[y][x] == EMPTY_PIXEL) {

                    grid.cells[y][x] = FILL_PIXEL;
                }
            }
        }
    }
}
```

## Проверка работы программы

В меню предусмотрен запуск автоматических тестов (пункт 7). Проверяются построение отрезков в разных октантах, граничные случаи, выпуклость многоугольника и работа алгоритмов заливки.

После построения выводится количество пикселей границы и заливки. Для отрезков дополнительно вычисляются длина и число шагов.

## Сохранение изображения

Результат можно сохранить в формате PGM. Файл создаётся в папке `output` и содержит изображение с белым фоном, чёрной границей и серой заливкой.

## Сборка и запуск

```powershell
g++ -std=c++17 -Iinclude main.cpp src/Grid.cpp src/Input.cpp src/Line.cpp src/Polygon.cpp src/Fill.cpp src/Statistics.cpp src/ImageWriter.cpp src/Menu.cpp src/Tests.cpp -o main.exe
.\main.exe
```
#   a n g e m - l a b - 1  
 #   a n g e m - l a b - 1  
 