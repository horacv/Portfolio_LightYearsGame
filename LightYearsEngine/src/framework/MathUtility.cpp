#include "framework/MathUtility.h"

#include "box2d/b2_types.h"

constexpr float HALF_CIRCLE = 180.0f;

namespace ly
{
    sf::Vector2f RotationToVector(const float rotation)
    {
        const float radians = DegreeToRadians(rotation);
        return {cos(radians), sin(radians)};
    }

    float DegreeToRadians(const float degrees)
    {
        return static_cast<float>(degrees *  M_PI / HALF_CIRCLE);
    }

    float RadiansToDegrees(const float radians)
    {
        return static_cast<float>(radians * HALF_CIRCLE / M_PI);
    }

    float LerpFloat(const float a, const float b, float alpha)
    {
        if (alpha > 1.f)
            alpha = 1.f;
        if (alpha < 0.f)
            alpha = 0.f;

        return a + (b - a) * alpha;
    }

    sf::Color LerpColor(const sf::Color& a, const sf::Color& b, const float alpha)
    {
        sf::Color color;

        color.r = static_cast<uint8>(LerpFloat(a.r, b.r, alpha));
        color.g = static_cast<uint8>(LerpFloat(a.g, b.g, alpha));
        color.b = static_cast<uint8>(LerpFloat(a.b, b.b, alpha));
        color.a = static_cast<uint8>(LerpFloat(a.a, b.a, alpha));

        return color;
    }

    sf::Vector2f LerpVector2(const sf::Vector2f& a, const sf::Vector2f& b, const float alpha)
    {
        sf::Vector2f vector2;

        vector2.x = LerpFloat(a.x, b.x, alpha);
        vector2.y = LerpFloat(a.y, b.y, alpha);

        return vector2;
    }

    sf::Vector2f RandomUnitVector2f()
    {
        const float x = RandomInRange(-1.f, 1.f);
        const float y = RandomInRange(-1.f, 1.f);
        return sf::Vector2f{x, y};
    }

    sf::Vector2f RandomInRangeVector2f(const sf::Vector2f& min, const sf::Vector2f& max)
    {
        const float x = RandomInRange(min.x, max.x);
        const float y = RandomInRange(min.y, max.y);
        return {x, y};
    }

    float RandomInRange(const float min, const float max)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution dis(min, max);
        return dis(gen);
    }

    int RandomInRange(const int min, const int max)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution dis(static_cast<float>(min), static_cast<float>(max));
        return static_cast<int>(dis(gen));
    }

    float NormalizeFloat(const float value, const float min, const float max)
    {
        return (value - min) / (max - min);
    }

    float MillisecondsToSeconds(const int milliseconds)
    {
        return static_cast<float>(milliseconds) * 0.001f;
    }

    int SecondsToMilliseconds(const float seconds)
    {
        return static_cast<int>(seconds * 1000.f);
    }

}
