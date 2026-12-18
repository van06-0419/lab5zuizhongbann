#include "Dust.h"
#include "Painter.h"
#include <algorithm>

namespace
{
    constexpr double backgroundComponent = 1.0;

    double fadeToBackground(double component, double k)
    {
        return component * k + backgroundComponent * (1. - k);
    }
}

Dust::Dust(const Point &position, const Velocity &velocity,
           const Color &color, double radius, double lifetime,
           double timeToLive)
    : position(position), velocity(velocity), color(color), radius(radius),
      lifetime(std::max(lifetime, 1e-6)),
      timeToLive(timeToLive > 0. ? std::min(timeToLive, std::max(lifetime, 1e-6))
                                 : std::max(lifetime, 1e-6)) {}

void Dust::update(double dt)
{
    position = position + velocity.vector() * dt;
    timeToLive -= dt;
}

void Dust::draw(Painter &painter) const
{
    if (!isAlive())
    {
        return;
    }

    const double k = std::clamp(timeToLive / lifetime, 0., 1.);

    if (k < 0.05)
    {
        return;
    }

    const Color fadedColor(fadeToBackground(color.red(), k),
                           fadeToBackground(color.green(), k),
                           fadeToBackground(color.blue(), k));
    const double currentRadius = radius * (0.3 + 0.7 * k);

    painter.draw(position, currentRadius, fadedColor);
}

bool Dust::isAlive() const
{
    return timeToLive > 0.;
}

double Dust::timeLeft() const
{
    return std::max(timeToLive, 0.);
}
