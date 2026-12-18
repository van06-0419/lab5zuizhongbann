#include "World.h"
#include "Painter.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <random>

static constexpr double timePerTick = 0.001;

namespace
{
    constexpr double twoPi = 6.283185307179586;
    constexpr int minParticlesPerCollision = 6;
    constexpr int maxParticlesPerCollision = 24;
    constexpr double speedForMaxParticles = 1500.; // скорость сближения -> максимум
    constexpr double dustSpeedMin = 60.;
    constexpr double dustSpeedMax = 300.;
    constexpr double dustLifetimeMin = 0.45;
    constexpr double dustLifetimeMax = 0.9;
    constexpr double dustRadiusMin = 8.;
    constexpr double dustRadiusMax = 16.;
    constexpr size_t maxDustCount = 3000;

    constexpr double simulationDuration = 10.;

    std::mt19937 &randomEngine()
    {
        static std::mt19937 engine{std::random_device{}()};
        return engine;
    }

    double randomValue(double from, double to)
    {
        std::uniform_real_distribution<double> distribution(from, to);
        return distribution(randomEngine());
    }

    double mix(double a, double b, double ratio)
    {
        return a * ratio + b * (1. - ratio);
    }
}

std::istream &operator>>(std::istream &stream, Point &point)
{
    stream >> point.x >> point.y;
    return stream;
}

std::istream &operator>>(std::istream &stream, Color &color)
{
    double r, g, b;
    stream >> r >> g >> b;
    color = Color(r, g, b);
    return stream;
}

World::World(const std::string &worldFilePath)
{
    std::ifstream stream(worldFilePath);

    stream >> topLeft >> bottomRight;
    physics.setWorldBox(topLeft, bottomRight);

    Point center;
    Point velocityVector;
    Color color;
    double radius;
    bool isCollidable;

    while (stream.peek(), stream.good())
    {
        stream >> center >> velocityVector;
        stream >> color;
        stream >> radius;
        stream >> std::boolalpha >> isCollidable;

        Ball ball(center, Velocity(velocityVector), color, radius, isCollidable);
        balls.push_back(ball);
    }
}

void World::show(Painter &painter) const
{
    painter.draw(topLeft, bottomRight, Color(1, 1, 1));

    for (const Ball &ball : balls)
    {
        ball.draw(painter);
    }

    for (const Dust &particle : dust)
    {
        particle.draw(painter);
    }
}

void World::update(double time)
{
    time += restTime;
    const auto ticks = static_cast<size_t>(std::floor(time / timePerTick));
    restTime = time - double(ticks) * timePerTick;

    const double dt = double(ticks) * timePerTick;
    updateDust(dt);

    std::vector<Collision> collisions;
    physics.update(balls, ticks, &collisions);

    spawnDust(collisions);

    elapsedTime += dt;
}

void World::spawnDust(const std::vector<Collision> &collisions)
{
    const double timeBeforeFreeze =
        std::max(simulationDuration - elapsedTime, 0.);
    if (timeBeforeFreeze <= 0.)
    {
        return;
    }

    for (const Collision &collision : collisions)
    {
        if (dust.size() >= maxDustCount)
        {
            return;
        }

        const double strength =
            std::clamp(collision.speed / speedForMaxParticles, 0., 1.);
        const int count = static_cast<int>(
            std::lround(minParticlesPerCollision +
                        (maxParticlesPerCollision - minParticlesPerCollision) *
                            strength));

        for (int i = 0; i < count; ++i)
        {
            if (dust.size() >= maxDustCount)
            {
                return;
            }

            const double ratio = randomValue(0., 1.);
            const Color color(mix(collision.colorA.red(), collision.colorB.red(), ratio),
                              mix(collision.colorA.green(), collision.colorB.green(), ratio),
                              mix(collision.colorA.blue(), collision.colorB.blue(), ratio));

            const double lifetime =
                randomValue(dustLifetimeMin, dustLifetimeMax);

            dust.emplace_back(
                collision.position,
                Velocity(randomValue(dustSpeedMin, dustSpeedMax),
                         randomValue(0., twoPi)),
                color,
                randomValue(dustRadiusMin, dustRadiusMax),
                lifetime,
                std::min(lifetime, timeBeforeFreeze));
        }
    }
}

void World::updateDust(double dt)
{
    if (dt <= 0.)
    {
        return;
    }

    for (Dust &particle : dust)
    {
        particle.update(dt);
    }

    dust.erase(std::remove_if(dust.begin(), dust.end(),
                              [](const Dust &particle)
                              {
                                  return !particle.isAlive();
                              }),
               dust.end());
}

size_t World::getDustCount() const
{
    return dust.size();
}
