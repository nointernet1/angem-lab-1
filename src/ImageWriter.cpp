#include "ImageWriter.h"
#include <filesystem>
#include <fstream>

bool saveGridToPGM(const Grid& grid, const std::string& fileName) {

    // Создаём папку, если она ещё не существует.
    std::filesystem::path directory = std::filesystem::path(fileName).parent_path();
    if (!directory.empty()) {
        std::error_code error;
        std::filesystem::create_directories(directory, error);
        if (error) {
            return false;
        }
    }
    std::ofstream file(fileName);

    if (!file.is_open()) {
        return false;
    }

    // P2 — текстовый формат PGM, в котором пиксели записываются числами.
    file << "P2\n";
    file << GRID_WIDTH << " " << GRID_HEIGHT << "\n";
    file << BACKGROUND_COLOR << '\n';

    // Строки записываются сверху вниз, чтобы изображение
    // соответствовало обычному расположению строк в графическом файле.
    for (int row = GRID_HEIGHT - 1; row >= 0; row--) {

        for (int column = 0; column < GRID_WIDTH; column++) {

            int color = BACKGROUND_COLOR;

            if (grid.cells[row][column] == LINE_PIXEL) {
                color = BOUNDARY_COLOR;
            }
            else if (grid.cells[row][column] == FILL_PIXEL) {
                color = FILL_COLOR;
            }

            file << color << ' ';
        }

        file << '\n';
    }

    file.close();

    return file.good();
}
