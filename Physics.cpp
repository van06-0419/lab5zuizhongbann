#include "Physics.h"
#include <cmath>

double dot(const Point& lhs, const Point& rhs) {
    return lhs.x * rhs.x + lhs.y * rhs.y;
}

Physics::Physics(double timePerTick) : timePerTick{timePerTick} {}

void Physics::setWorldBox(const Point& tl, const Point& br) {
    this->topLeft = tl;
    this->bottomRight = br;
}

void Physics::update(std::vector<Ball>& balls, const size_t ticks,
                     std::vector<Collision>* collisions) const {
    for (size_t i = 0; i < ticks; ++i) {
        move(balls);
        collideWithBox(balls);
        collideBalls(balls, collisions);
    }
}

void Physics::collideBalls(std::vector<Ball>& balls,
                           std::vector<Collision>* collisions) const {
    for (auto a = balls.begin(); a != balls.end(); ++a) {
        for (auto b = std::next(a); b != balls.end(); ++b) {
            if (!a->getIsCollidable() || !b->getIsCollidable()) {
                continue;
            }
            
            const double distanceBetweenCenters2 =
                distance2(a->getCenter(), b->getCenter());
            const double collisionDistance = a->getRadius() + b->getRadius();
            const double collisionDistance2 =
                collisionDistance * collisionDistance;

            if (distanceBetweenCenters2 < collisionDistance2) {
                processCollision(*a, *b, distanceBetweenCenters2, collisions);
            }
        }
    }
}

void Physics::collideWithBox(std::vector<Ball>& balls) const {
    for (Ball& ball : balls) {
        if (!ball.getIsCollidable()) {
            continue;
        }
        
        const Point p = ball.getCenter();
        const double r = ball.getRadius();
        auto isOutOfRange = [](double v, double lo, double hi) {
            return v < lo || v > hi;
        };

        if (isOutOfRange(p.x, topLeft.x + r, bottomRight.x - r)) {
            Point vector = ball.getVelocity().vector();
            vector.x = -vector.x;
            ball.setVelocity(vector);
        } else if (isOutOfRange(p.y, topLeft.y + r, bottomRight.y - r)) {
            Point vector = ball.getVelocity().vector();
            vector.y = -vector.y;
            ball.setVelocity(vector);
        }
    }
}

void Physics::move(std::vector<Ball>& balls) const {
    for (Ball& ball : balls) {
        Point newPos =
            ball.getCenter() + ball.getVelocity().vector() * timePerTick;
        ball.setCenter(newPos);
    }
}

void Physics::processCollision(Ball& a, Ball& b,
                               double distanceBetweenCenters2,
                               std::vector<Collision>* collisions) const {
    const double distanceBetweenCenters = std::sqrt(distanceBetweenCenters2);

    // Центры шаров могут совпасть: тогда ниже будет деление на ноль
    // и все скорости превратятся в NaN.
    if (distanceBetweenCenters < 1e-12) {
        return;
    }

    const Point normal =
        (b.getCenter() - a.getCenter()) / distanceBetweenCenters;

    const Point aV = a.getVelocity().vector();
    const Point bV = b.getVelocity().vector();

    const double approachSpeed = dot(aV - bV, normal);

    const double p =
        2 * (dot(aV, normal) - dot(bV, normal)) / (a.getMass() + b.getMass());

    a.setVelocity(Velocity(aV - normal * p * a.getMass()));
    b.setVelocity(Velocity(bV + normal * p * b.getMass()));

    if (collisions != nullptr && approachSpeed > 0.) {
        // Точка контакта лежит на поверхности шара a со стороны шара b
        Collision collision;
        collision.position = a.getCenter() + normal * a.getRadius();
        collision.speed = approachSpeed;
        collision.colorA = a.getColor();
        collision.colorB = b.getColor();
        collisions->push_back(collision);
    }
}
