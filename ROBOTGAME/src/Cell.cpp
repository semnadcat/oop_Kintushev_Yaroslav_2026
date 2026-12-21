#include "Cell.h"
#include "Status.h"
#include "Constants.h"
#include <cstdlib>
#include <utility>
Cell::Cell(bool passable)
    : factory(false),
      passable(passable),
      visible(false),
      discovered(false),
      movementCost(GameConstants::Cell::DEFAULT_MOVEMENT_COST),
      robot(nullptr)
{
}
Cell::~Cell() = default;
Cell::Cell(Cell&&) noexcept = default;
Cell& Cell::operator=(Cell&&) noexcept = default;
bool Cell::isPassable() const
{
    return passable;
}
bool Cell::hasRobot() const
{
    return robot != nullptr;
}
Robot* Cell::getRobot() const
{
    return robot;
}
bool Cell::placeRobot(Robot* newRobot)
{
    if (!passable || robot != nullptr || newRobot == nullptr)
    {
        return false;
    }
    robot = newRobot;
    return true;
}
bool Cell::setPassable(bool value)
{
    if ((!value && robot != nullptr) || (value && factory))
    {
        return false;
    }
    passable = value;
    return true;
}
Robot* Cell::removeRobot()
{
    Robot* removedRobot = robot;
    robot = nullptr;
    return removedRobot;
}
int Cell::getMovementCost() const
{
    return movementCost;
}
bool Cell::setMovementCost(int cost)
{
    if (cost <= 0 || cost > GameConstants::Cell::HIGH_MOVEMENT_COST)
    {
        return false;
    }
    movementCost = cost;
    return true;
}
bool Cell::isVisible() const
{
    return visible;
}
bool Cell::isDiscovered() const
{
    return discovered;
}
void Cell::setVisible(bool value)
{
    visible = value;
}
void Cell::setDiscovered(bool value)
{
    discovered = value;
}
bool Cell::isFactory() const
{
    return factory;
}
bool Cell::setFactory(bool value)
{
    if (value && robot != nullptr)
    {
        return false;
    }
    factory = value;
    if (value)
    {
        passable = false;
    }
    return true;
}
bool Cell::addStatus(std::unique_ptr<Status> status)
{
    if (!passable || status == nullptr || statuses.size() >= GameConstants::Cell::MAX_STATUSES)
    {
        return false;
    }
    statuses.push_back(std::move(status));
    return true;
}
std::unique_ptr<Status> Cell::takeRandomStatus(std::mt19937& random)
{
    if (statuses.empty())
    {
        return nullptr;
    }
    const auto index = std::uniform_int_distribution<std::size_t>(0, statuses.size() - 1)(random);
    std::unique_ptr<Status> selectedStatus =
        std::move(statuses[index]);
    statuses.erase(statuses.begin() + index);
    return selectedStatus;
}
int Cell::getStatusCount() const
{
    return static_cast<int>(statuses.size());
}