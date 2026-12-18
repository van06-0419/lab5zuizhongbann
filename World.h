#pragma once
#include "Ball.hpp"
#include "Dust.h"
#include "Physics.h"
#include <vector>
#include <string>

class Painter;

class World {
  public:
    World(const std::string& worldFilePath);
    void show(Painter& painter) const;
    void update(double time);

    size_t getDustCount() const;

  private:
    void spawnDust(const std::vector<Collision>& collisions);
    void updateDust(double dt);

  private:
    Point topLeft;
    Point bottomRight;
    Physics physics;
    std::vector<Ball> balls;
    std::vector<Dust> dust;
    double restTime = 0.;
    double elapsedTime = 0.;
};
