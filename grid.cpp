#include "grid.h"
#include <iostream>
#include <fstream>

Grid::Grid() {
    clear();
}

void Grid::clear() {
    for (int row = 0; row < GRID_HEIGHT; ++row) {
        for (int col = 0; col < GRID_WIDTH; ++col) {
            cells[row][col] = EMPTY_CHAR;
        }
    }
}

void Grid::print() const {
    std::cout << "\n";
    for (int row = 0; row < GRID_HEIGHT; ++row) {
        int displayY = GRID_HEIGHT - 1 - row;
        if (displayY < 10) {
            std::cout << " " << displayY << " ";
        } else {
            std::cout << displayY << " ";
        }
        for (int col = 0; col < GRID_WIDTH; ++col) {
            std::cout << cells[displayY][col] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "    ";
    for (int col = 0; col < GRID_WIDTH; ++col) {
        if (col % 10 == 0) {
            std::cout << col / 10 << " ";
        } else {
            std::cout << "  ";
        }
    }
    std::cout << "\n    ";
    for (int col = 0; col < GRID_WIDTH; ++col) {
        std::cout << col % 10 << " ";
    }
    std::cout << "\n";
}

bool Grid::isValid(int x, int y) const {
    return (x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT);
}

void Grid::setPixel(int x, int y, char symbol) {
    if (isValid(x, y)) {
        cells[y][x] = symbol;
    }
}

char Grid::getPixel(int x, int y) const {
    if (isValid(x, y)) {
        return cells[y][x];
    } else {
        return ' ';
    }
}

void Grid::exportToPPM(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return;
    }
    
    out << "P3\n" << GRID_WIDTH << " " << GRID_HEIGHT << "\n255\n";
    for (int row = GRID_HEIGHT - 1; row >= 0; --row) {
        for (int col = 0; col < GRID_WIDTH; ++col) {
            char c = cells[row][col];
            if (c == BORDER_CHAR) {
                out << "0 0 0 ";
            } else if (c == FILL_CHAR) {
                out << "255 0 0 ";
            } else if (c == DDA_CHAR) {
                out << "0 255 0 ";
            } else {
                out << "255 255 255 ";
            }
        }
        out << "\n";
    }
}