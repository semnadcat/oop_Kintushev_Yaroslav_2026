#ifndef GAME_FIELD_H
#define GAME_FIELD_H
#include <vector>
#include "Constants.h"
#include "Cell.h"
class GameField
{
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> cells;
public:
    GameField(int width, int height);
    int getWidth() const;
    int getHeight() const;
    bool isInside(int x, int y) const;
    Cell* getCell(int x, int y);
    const Cell* getCell(int x, int y) const;
    bool setCellPassable(int x, int y, bool passable);
};
#endif