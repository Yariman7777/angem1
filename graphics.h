#ifndef graphics_h
#define graphics_h

#include "grid.h"
#include "point.h"
#include <vector>

int drawLineBresenham(Grid& grid, Point start, Point end);
int drawLineDDA(Grid& grid, Point start, Point end);
int floodFill(Grid& grid, int startX, int startY, bool use8Connectivity);
int scanlineFill(Grid& grid, const std::vector<Point>& vertices);

#endif