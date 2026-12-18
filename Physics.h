#pragma once
#include "Ball.hpp"
#include <vector>

struct Collision {
    Point position;   // точка контакта в мировых координатах
    double speed{};   // скорость сближения центров в момент удара
    Color colorA;     // цвет первого шара
    Color colorB;     // цвет второго шара
};

class Physics {
  public:
    Physics(double timePerTick = 0.001);
    void setWorldBox(const Point& topLeft, const Point& bottomRight);
    void update(std::vector<Ball>& balls, size_t ticks,
                  std::vector<Collision>* collisions = nullptr) const;

  private:
    void collideBalls(std::vector<Ball>& balls,
                      std::vector<Collision>* collisions) const;
    void collideWithBox(std::vector<Ball>& balls) const;
    void move(std::vector<Ball>& balls) const;
    void processCollision(Ball& a, Ball& b,
                          double distanceBetweenCenters2,
                          std::vector<Collision>* collisions) const;

  private:
    Point topLeft;
    Point bottomRight;
    double timePerTick;
};
