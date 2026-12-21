#include "GameField.h"
#include "Constants.h"
#include <stdexcept>
GameField::GameField(int width, int height)
    : width(width),
      height(height)
{
    if (width < GameConstants::Field::MIN_SIZE || width > GameConstants::Field::MAX_SIZE ||
        height < GameConstants::Field::MIN_SIZE || height > GameConstants::Field::MAX_SIZE)
    {
        throw std::invalid_argument("Invalid game field size");
    }
    cells.resize(height);
    for (auto& row : cells)
    {
        row.resize(width);
    }
}
int GameField::getWidth() const
{
    return width;
}
int GameField::getHeight() const
{
    return height;
}
bool GameField::isInside(int x, int y) const
{
    return x >= 0 && x < width &&
           y >= 0 && y < height;
}
Cell* GameField::getCell(int x, int y)
{
    if (!isInside(x, y))
    {
        return nullptr;
    }
    return &cells[y][x];
}
const Cell* GameField::getCell(int x, int y) const
{
    if (!isInside(x, y))
    {
        return nullptr;
    }
    return &cells[y][x];
}
bool GameField::setCellPassable(int x, int y, bool passable)
{
    Cell* cell = getCell(x, y);
    if (cell == nullptr)
    {
        return false;
    }
    return cell->setPassable(passable);
}