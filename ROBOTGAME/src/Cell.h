#ifndef CELL_H
#define CELL_H
#include "Robot.h"
#include <memory>
#include <random>
#include <vector>
class Status;
class Cell
{
private:
	friend class GameSave;
    bool factory;
    bool passable;
    bool visible;
    bool discovered;
    int movementCost;
    Robot* robot;
    std::vector<std::unique_ptr<Status>> statuses;
public:
    explicit Cell(bool passable = true);
    ~Cell();
    Cell(const Cell&) = delete;
    Cell& operator=(const Cell&) = delete;
    Cell(Cell&&) noexcept;
    Cell& operator=(Cell&&) noexcept;
    int getMovementCost() const;
    int getStatusCount() const;
    bool isFactory() const;
    bool isPassable() const;
    bool hasRobot() const;
    bool setPassable(bool value);
    bool setMovementCost(int cost);
    bool isVisible() const;
    bool isDiscovered() const;
    Robot* getRobot() const;
    bool setFactory(bool value);
    bool placeRobot(Robot* newRobot);
    Robot* removeRobot();
    void setVisible(bool value);
    void setDiscovered(bool value);
    bool addStatus(std::unique_ptr<Status> status);
    std::unique_ptr<Status> takeRandomStatus(std::mt19937& random);
};
#endif