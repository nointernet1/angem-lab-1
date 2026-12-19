<h1>Лабораторная работа № 1</h1>

<h2>Растеризация отрезков и заливка замкнутых областей</h2>

<p>Цель работы — реализовать алгоритмы построения отрезков и заливки многоугольников на растровой сетке. Работа выполнена на C++ без использования графических библиотек.</p>

<p>В программе используется сетка размером 40×20. Пустые клетки обозначаются символом <code>.</code>, граница — <code>#</code>, заливка — <code>*</code>. Ввод координат и выбор алгоритма осуществляются через консольное меню.</p>

<h2>Структура проекта</h2>

<table>
<thead><tr><th>Файл</th><th>Назначение</th></tr></thead>
<tbody>
<tr><td><code>main.cpp</code></td><td>Запуск программы</td></tr>
<tr><td><code>Constants.h</code></td><td>Константы</td></tr>
<tr><td><code>Grid.cpp</code></td><td>Работа с сеткой</td></tr>
<tr><td><code>Input.cpp</code></td><td>Ввод точек и вершин</td></tr>
<tr><td><code>Menu.cpp</code></td><td>Главное меню</td></tr>
<tr><td><code>Line.cpp</code></td><td>Построение отрезков</td></tr>
<tr><td><code>Polygon.cpp</code></td><td>Построение многоугольников</td></tr>
<tr><td><code>Fill.cpp</code></td><td>Алгоритмы заливки</td></tr>
<tr><td><code>Statistics.cpp</code></td><td>Подсчёт пикселей, длины и шагов</td></tr>
<tr><td><code>ImageWriter.cpp</code></td><td>Сохранение изображения</td></tr>
<tr><td><code>Tests.cpp</code></td><td>Автоматические тесты</td></tr>
</tbody></table>

<p>Файлы с реализациями находятся в папке <code>src</code>, заголовочные файлы — в <code>include</code>.</p>

<h2>Реализация алгоритмов</h2>

<h3>Алгоритм Брезенхэма</h3>

<pre><code class="language-cpp">void drawLine(Grid&amp; grid,
              Point startPoint,
              Point endPoint) {

    // Для совпадающих точек достаточно закрасить один пиксель.
    if (startPoint.x == endPoint.x &amp;&amp;
        startPoint.y == endPoint.y) {

        grid.cells[startPoint.y][startPoint.x] = LINE_PIXEL;
        return;
    }
    // На сколько клеток отрезок смещается по горизонтали и вертикали, независимо от направления движения.
    int deltaX = std::abs(endPoint.x - startPoint.x);
    int deltaY = std::abs(endPoint.y - startPoint.y);


    // Если отрезок круче 45 градусов, меняем координаты местами,
    // чтобы ведущей координатой всегда стала X.
    bool steep = deltaY &gt; deltaX;

    if (steep) {
        std::swap(startPoint.x, startPoint.y);
        std::swap(endPoint.x, endPoint.y);
    }

    // Упорядочиваем точки, чтобы обход всегда шёл по возрастанию X.
    if (startPoint.x &gt; endPoint.x) {
        std::swap(startPoint, endPoint);
    }

    deltaX = endPoint.x - startPoint.x;
    deltaY = std::abs(endPoint.y - startPoint.y);

    // Знак определяет направление движения по Y.
    int yStep = (startPoint.y &lt; endPoint.y) ? 1 : -1;

    // Начальное значение параметра решения Брезенхэма.
    int error = 2 * deltaY - deltaX;

    int currentY = startPoint.y;

    for (int currentX = startPoint.x;
         currentX &lt;= endPoint.x;
         currentX++) {

        // Возвращаем координаты к исходному порядку,
        // если перед этим меняли X и Y местами.
        if (steep) {
            grid.cells[currentX][currentY] = LINE_PIXEL;
        } else {
            grid.cells[currentY][currentX] = LINE_PIXEL;
        }

        // Если ошибка неотрицательная, выбираем диагональный шаг.
        if (error &gt;= 0) {
            currentY += yStep;
            error -= 2 * deltaX;
        }

        // Учитываем продвижение по ведущей координате.
        error += 2 * deltaY;
    }
}</code></pre>

<h3>Алгоритм DDA</h3>

<pre><code class="language-cpp">void drawLineDDA(Grid&amp; grid,
                 Point startPoint,
                 Point endPoint) {

    int deltaX = endPoint.x - startPoint.x;
    int deltaY = endPoint.y - startPoint.y;

    // Совпадающие точки не требуют дополнительных шагов.
    if (deltaX == 0 &amp;&amp; deltaY == 0) {
        grid.cells[startPoint.y][startPoint.x] = LINE_PIXEL;
        return;
    }

    int steps = std::max(std::abs(deltaX), std::abs(deltaY));

    // приращения координат
    double xIncrement = static_cast&lt;double&gt;(deltaX) / steps;
    double yIncrement = static_cast&lt;double&gt;(deltaY) / steps;

    double currentX = startPoint.x;
    double currentY = startPoint.y;

    for (int step = 0; step &lt;= steps; step++) {

        int pixelX = static_cast&lt;int&gt;(std::round(currentX));
        int pixelY = static_cast&lt;int&gt;(std::round(currentY));

        if (isValidPoint({pixelX, pixelY})) {
            grid.cells[pixelY][pixelX] = LINE_PIXEL;
        }

        currentX += xIncrement;
        currentY += yIncrement;
    }
}</code></pre>

<h3>Построение многоугольника</h3>

<p>Пользователь вводит от 3 до 8 вершин. После проверки выпуклости соседние вершины соединяются алгоритмом Брезенхэма.</p>

<pre><code class="language-cpp">void drawPolygon(Grid&amp; grid, const std::vector&lt;Point&gt;&amp; vertices) {

    int vertexCount = static_cast&lt;int&gt;(vertices.size());

    for (int i = 0; i &lt; vertexCount; i++) {

        // Следующая вершина определяется циклически,
        // чтобы последняя вершина соединялась с первой.
        int next = (i + 1) % vertexCount;

        drawLine(grid, vertices[i], vertices[next]);
    }
}</code></pre>

<h3>Flood Fill</h3>

<p>Заливка начинается с точки внутри контура. Для обхода соседних пустых клеток используется стек. Реализованы два варианта: с 4-связностью и 8-связностью.</p>

<pre><code class="language-cpp">void fillArea(Grid&amp; grid, Point seed, bool eightConnected) {

    // Затравка должна находиться внутри сетки и указывать на пустую ячейку.
    if (!isValidPoint(seed) ||
        grid.cells[seed.y][seed.x] != EMPTY_PIXEL) {
        return;
    }

    std::stack&lt;Point&gt; points;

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

        for (int i = 0; i &lt; neighborCount; i++) {

            Point neighbor = neighbors[i];

            if (isValidPoint(neighbor) &amp;&amp;
                grid.cells[neighbor.y][neighbor.x] == EMPTY_PIXEL) {

                // Помечаем клетку до добавления в стек,
                // чтобы исключить её повторное добавление.
                grid.cells[neighbor.y][neighbor.x] = FILL_PIXEL;

                points.push(neighbor);
            }
        }
    }
}</code></pre>

<p>При 8-связности возможна протечка через диагональную границу, поэтому для таких контуров используется 4-связная заливка.</p>

<h3>Scanline Fill</h3>

<pre><code class="language-cpp">void fillAreaScanline(Grid&amp; grid, const std::vector&lt;Point&gt;&amp; vertices) {

    if (vertices.size() &lt; MIN_VERTICES) {
        return;
    }
    int minY = vertices[0].y;
    int maxY = vertices[0].y;

    // Находим вертикальные границы многоугольника,
    // чтобы не проверять строки за его пределами.
    for (const Point&amp; vertex : vertices) {

        if (vertex.y &lt; minY) {
            minY = vertex.y;
        }

        if (vertex.y &gt; maxY) {
            maxY = vertex.y;
        }
    }

    // Обрабатываем строки снизу вверх.
    for (int y = minY; y &lt; maxY; y++) {

        std::vector&lt;double&gt; intersections; // Координаты пересечений тек строки с ребрами.

        // Проверяем каждое ребро многоугольника.
        for (std::size_t i = 0; i &lt; vertices.size(); i++) {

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
            if (y &gt;= lowerY &amp;&amp; y &lt; upperY) {

                double x = first.x +
                    static_cast&lt;double&gt;(y - first.y) *
                    (second.x - first.x) /
                    (second.y - first.y);

                intersections.push_back(x);
            }
        }

        // Упорядочиваем пересечения слева направо.
        std::sort(intersections.begin(), intersections.end());

        // Закрашиваем промежутки между парами пересечений.
        for (std::size_t i = 0; i + 1 &lt; intersections.size(); i += 2) {

            int startX = static_cast&lt;int&gt;(std::ceil(intersections[i]));
            int endX = static_cast&lt;int&gt;(std::floor(intersections[i + 1]));

            for (int x = startX; x &lt;= endX; x++) {

                Point pixel = {x, y};

                if (isValidPoint(pixel) &amp;&amp;
                    grid.cells[y][x] == EMPTY_PIXEL) {

                    grid.cells[y][x] = FILL_PIXEL;
                }
            }
        }
    }
}</code></pre>

<h2>Проверка работы программы</h2>

<p>В меню предусмотрен запуск автоматических тестов (пункт 7). Проверяются построение отрезков в разных октантах, граничные случаи, выпуклость многоугольника и работа алгоритмов заливки.</p>

<p>После построения выводится количество пикселей границы и заливки. Для отрезков дополнительно вычисляются длина и число шагов.</p>

<h2>Сохранение изображения</h2>

<p>Результат можно сохранить в формате PGM. Файл создаётся в папке <code>output</code> и содержит изображение с белым фоном, чёрной границей и серой заливкой.</p>

<h2>Сборка и запуск</h2>

<pre><code class="language-powershell">g++ -std=c++17 -Iinclude main.cpp src/Grid.cpp src/Input.cpp src/Line.cpp src/Polygon.cpp src/Fill.cpp src/Statistics.cpp src/ImageWriter.cpp src/Menu.cpp src/Tests.cpp -o main.exe
.\main.exe</code></pre>
