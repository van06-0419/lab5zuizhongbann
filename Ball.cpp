#include "Ball.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Ball::Ball(const Point& center, const Velocity& velocity, const Color& color,
           double radius, bool isCollidable)
    : c(center), v(velocity), color(color), r(radius), isCollidable(isCollidable) 
{}

void Ball::setVelocity(const Velocity& vel) {
    v = vel;
}

void Ball::setCenter(const Point& newCenter) {
    c = newCenter;
}

Velocity Ball::getVelocity() const {
    return v;
}

Point Ball::getCenter() const {
    return c;
}

double Ball::getRadius() const {
    return r;
}

bool Ball::getIsCollidable() const {
    return isCollidable;
}

Color Ball::getColor() const {
    return color;
}

double Ball::getMass() const {
    return M_PI * r * r * r * 4.0 / 3.0;  // масса = 4/3·πr³
}

void Ball::draw(Painter& painter) const {
    painter.draw(c, r, color);
}

