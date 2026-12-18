#pragma once
#include "Point.h"
#include "Velocity.h"
#include "Color.h"

class Painter;
class Dust {
public:
    Dust(const Point& position, const Velocity& velocity,
         const Color& color, double radius, double lifetime,
         double timeToLive = -1.);

    void update(double dt);
    void draw(Painter& painter) const;
    bool isAlive() const;
    double timeLeft() const;

private:
    Point position;
    Velocity velocity;
    Color color;
    double radius;
    double lifetime;
    double timeToLive;
};
