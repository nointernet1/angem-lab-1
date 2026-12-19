#include "Polygon.h"
#include "Line.h"

bool isConvexPolygon(const std::vector<Point>& vertices) {

    int vertexCount = static_cast<int>(vertices.size());

    if (vertexCount < MIN_VERTICES || vertexCount > MAX_VERTICES) {
        return false;
    }
    int direction = 0;

    for (int i = 0; i < vertexCount; i++) {

        Point a = vertices[i];
        Point b = vertices[(i + 1) % vertexCount];
        Point c = vertices[(i + 2) % vertexCount];

        int crossProduct =
            (b.x - a.x) * (c.y - b.y) -
            (b.y - a.y) * (c.x - b.x);

        // Нулевой результат означает, что три соседние
        // вершины лежат на одной прямой.
        if (crossProduct == 0) {
            return false;
        }

        int currentDirection = (crossProduct > 0) ? 1 : -1;

        // Все повороты должны иметь одинаковое направление.
        if (direction != 0 && currentDirection != direction) {
            return false;
        }

        direction = currentDirection;

        // Для выпуклого контура остальные вершины лежат строго
        // с одной стороны каждого ребра. Это исключает самопересечения.
        for (int j = 0; j < vertexCount; j++) {
            if (j == i || j == (i + 1) % vertexCount) {
                continue;
            }
            const Point& point = vertices[j];
            int side = (b.x - a.x) * (point.y - a.y) -
                       (b.y - a.y) * (point.x - a.x);
            if (side == 0 || (side > 0 ? 1 : -1) != direction) {
                return false;
            }
        }
    }

    return true;
}

void drawPolygon(Grid& grid, const std::vector<Point>& vertices) {

    int vertexCount = static_cast<int>(vertices.size());

    for (int i = 0; i < vertexCount; i++) {

        // Следующая вершина определяется циклически,
        // чтобы последняя вершина соединялась с первой.
        int next = (i + 1) % vertexCount;

        drawLine(grid, vertices[i], vertices[next]);
    }
}
