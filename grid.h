#ifndef grid_h
#define grid_h

#include <string>

const int GRID_WIDTH = 40;
const int GRID_HEIGHT = 20;
const char EMPTY_CHAR = '.';
const char BORDER_CHAR = '#';
const char FILL_CHAR = '*';
const char DDA_CHAR = 'o';

class Grid {
private:
    char cells[GRID_HEIGHT][GRID_WIDTH];

public:
    Grid();
    void clear();
    void print() const;
    bool isValid(int x, int y) const;
    void setPixel(int x, int y, char symbol);
    char getPixel(int x, int y) const;
    void exportToPPM(const std::string& filename) const;
};

#endif