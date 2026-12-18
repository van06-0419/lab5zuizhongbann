#pragma once
#include "Painter.h"
#include "Point.h"
#include "Velocity.h"
#include "Color.h"

class Ball {
private:
    Point c;
    Velocity v;
    Color color;
    double r{};
    bool isCollidable{true};

public:
    Ball() = default;
    Ball(const Point& center, const Velocity& velocity, const Color& color, 
         double radius, bool isCollidable);
    
    void setVelocity(const Velocity& velocity);
    void setCenter(const Point& center);
    Velocity getVelocity() const;
    Point getCenter() const;
    double getRadius() const;
    bool getIsCollidable() const;
    Color getColor() const;
    double getMass() const;
    void draw(Painter& painter) const;
};
