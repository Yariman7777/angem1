#include <iostream>
#include <vector>
#include <string>
#include "grid.h"
#include "graphics.h"

Point readPoint(const std::string& prompt, const Grid& grid) {
    Point p;
    while (true) {
        std::cout << prompt;
        if (std::cin >> p.x >> p.y) {
            if (grid.isValid(p.x, p.y)) {
                return p;
            } else {
                std::cerr << "Error: out of bounds (0-39 X, 0-19 Y)!\n";
            }
        } else {
            std::cin.clear(); 
            std::cin.ignore(10000, '\n');
            std::cerr << "Error: enter two integers.\n";
        }
    }
}

int main() {
    Grid grid;
    int choice;

    do {
        std::cout << "\n===MENU (Computer Graphics)===\n";
        std::cout << "1. Draw Line\n";
        std::cout << "2. Draw Triangle\n";
        std::cout << "3. Flood Fill\n";
        std::cout << "4. Scanline Fill\n";
        std::cout << "5. Demo Leakage (clears grid)\n";
        std::cout << "6. Save to PPM Image\n";
        std::cout << "7. Clear Grid\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                int algoChoice;
                std::cout << "Select algorithm (1 - Bresenham, 2 - DDA): ";
                std::cin >> algoChoice;
                
                Point start = readPoint("Start point (x y): ", grid);
                Point end = readPoint("End point (x y): ", grid);
                
                if (algoChoice == 1) {
                    drawLineBresenham(grid, start, end);
                } else {
                    drawLineDDA(grid, start, end);
                }
                grid.print();
                break;
            }
            case 2: {
                std::cout << "Drawing triangle using Bresenham...\n";
                Point v1 = readPoint("Vertex 1 (x y): ", grid);
                Point v2 = readPoint("Vertex 2 (x y): ", grid);
                Point v3 = readPoint("Vertex 3 (x y): ", grid);
                
                drawLineBresenham(grid, v1, v2);
                drawLineBresenham(grid, v2, v3);
                drawLineBresenham(grid, v3, v1);
                grid.print();
                break;
            }
            case 3: {
                Point seed = readPoint("Seed point inside (x y): ", grid);
                int mode;
                std::cout << "Connectivity (4 or 8): "; 
                std::cin >> mode;
                
                bool use8 = false;
                if (mode == 8) {
                    use8 = true;
                }
                
                floodFill(grid, seed.x, seed.y, use8);
                grid.print();
                break;
            }
            case 4: {
                std::cout << "Enter vertices of the polygon to fill mathematically:\n";
                std::vector<Point> vertices;
                vertices.push_back(readPoint("Vertex 1 (x y): ", grid));
                vertices.push_back(readPoint("Vertex 2 (x y): ", grid));
                vertices.push_back(readPoint("Vertex 3 (x y): ", grid));
                
                scanlineFill(grid, vertices);
                grid.print();
                break;
            }
            case 5: {
                grid.clear();
                std::cout << "Drawing a thin diagonal 'staircase'...\n";
                for (int i = 0; i < 10; ++i) {
                    grid.setPixel(i, i, BORDER_CHAR);
                }
                std::cout << "Running 8-connected flood fill from point (2, 5).\n";
                std::cout << "Watch how it leaks through the diagonal!\n";
                floodFill(grid, 2, 5, true); 
                grid.print();
                break;
            }
            case 6: {
                grid.exportToPPM("output.ppm");
                std::cout << "Saved to output.ppm\n";
                break;
            }
            case 7: {
                grid.clear();
                std::cout << "Grid cleared.\n";
                break;
            }
            case 0: {
                std::cout << "Exiting...\n"; 
                break;
            }
            default: {
                std::cout << "Invalid choice!\n";
            }
        }
    } while (choice != 0);

    return 0;
}