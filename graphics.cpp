#include "graphics.h"
#include <cmath>
#include <stack>
#include <queue>
#include <utility>
#include <algorithm>

int drawLineBresenham(Grid& grid, Point start, Point end) {
    int dx = std::abs(end.x - start.x);
    int dy = std::abs(end.y - start.y);
    int sx = (start.x < end.x) ? 1 : -1;
    int sy = (start.y < end.y) ? 1 : -1;
    int err = dx - dy; 
    int x = start.x;
    int y = start.y;
    int pixelCount = 0;
    
    while (true) {
        if (grid.isValid(x, y)) {
            grid.setPixel(x, y, BORDER_CHAR);
            pixelCount++;
        }
        
        if (x == end.x && y == end.y) {
            break;
        }
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
    return pixelCount;
}

int drawLineDDA(Grid& grid, Point start, Point end) {
    int dx = end.x - start.x;
    int dy = end.y - start.y;
    int steps = std::max(std::abs(dx), std::abs(dy));
    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;
    float x = start.x;
    float y = start.y;
    int pixelCount = 0;

    for (int i = 0; i <= steps; i++) {
        if (grid.getPixel(std::round(x), std::round(y)) == EMPTY_CHAR) {
            grid.setPixel(std::round(x), std::round(y), DDA_CHAR);
            pixelCount++;
        }
        x += xInc;
        y += yInc;
    }
    return pixelCount;
}

int floodFill(Grid& grid, int startX, int startY, bool use8Connectivity) {
    if (!grid.isValid(startX, startY) || grid.getPixel(startX, startY) != EMPTY_CHAR) {
        return 0;
    }

    std::stack<std::pair<int, int>> pixelStack;
    pixelStack.push({startX, startY});

    int dx[8] = {0, 0, -1, 1, -1, -1, 1, 1};
    int dy[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
    int neighbors = 4;
    
    if (use8Connectivity) {
        neighbors = 8;
    }
    
    int filledCount = 0;

    while (!pixelStack.empty()) {
        auto [x, y] = pixelStack.top();
        pixelStack.pop();

        if (grid.isValid(x, y) && grid.getPixel(x, y) == EMPTY_CHAR) {
            grid.setPixel(x, y, FILL_CHAR);
            filledCount++;
            for (int i = 0; i < neighbors; ++i) {
                pixelStack.push({x + dx[i], y + dy[i]});
            }
        }
    }
    return filledCount;
}

int scanlineFill(Grid& grid, const std::vector<Point>& vertices) {
    int minY = GRID_HEIGHT;
    int maxY = 0;
    
    for (const auto& p : vertices) {
        if (p.y < minY) {
            minY = p.y;
        }
        if (p.y > maxY) {
            maxY = p.y;
        }
    }
    
    int filledPixels = 0;

    for (int y = minY; y <= maxY; ++y) {
        std::vector<int> intersections;
        for (size_t i = 0; i < vertices.size(); ++i) {
            Point p1 = vertices[i];
            Point p2 = vertices[(i + 1) % vertices.size()];
            
            if (p1.y == p2.y) {
                continue;
            }
            
            if (y >= std::min(p1.y, p2.y) && y < std::max(p1.y, p2.y)) {
                int x = p1.x + (y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y);
                intersections.push_back(x);
            }
        }
        
        std::sort(intersections.begin(), intersections.end());

        for (size_t i = 0; i + 1 < intersections.size(); i += 2) {
            for (int x = intersections[i] + 1; x < intersections[i + 1]; ++x) {
                if (grid.isValid(x, y) && grid.getPixel(x, y) == EMPTY_CHAR) {
                    grid.setPixel(x, y, FILL_CHAR);
                    filledPixels++;
                }
            }
        }
    }
    return filledPixels;
}