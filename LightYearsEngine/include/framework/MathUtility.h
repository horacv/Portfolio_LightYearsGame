#ifndef ENGINE_MATH_UTILITY_H
#define ENGINE_MATH_UTILITY_H

#include <SFML/Graphics.hpp>

namespace ly
{
    sf::Vector2f RotationToVector(float rotation);
    float DegreeToRadians(float degrees);
    float RadiansToDegrees(float radians);

    // Linear Interpolation

    float LerpFloat(float a, float b, float alpha);
    sf::Color LerpColor(const sf::Color& a, const sf::Color& b, float alpha);
    sf::Vector2f LerpVector2(const sf::Vector2f& a, const sf::Vector2f& b, float alpha);

    // Randomization

    sf::Vector2f RandomUnitVector2f();
    sf::Vector2f RandomInRangeVector2f(const sf::Vector2f& min, const sf::Vector2f& max);
    // Exclusive
    float RandomInRange(float min, float max);
    // Exclusive
    int RandomInRange(int min, int max);

    float NormalizeFloat(float value, float min, float max);

    float MillisecondsToSeconds(int milliseconds);
    int SecondsToMilliseconds(float seconds);

#pragma region TEMPLATED FUNCTION DECLARATIONS

    // Vector2

    template<typename T>
    float GetVector2Length(sf::Vector2<T> Vector);
    template<typename T>
    void ScaleVector2(sf::Vector2<T>& Vector, float Amount);
    template<typename T>
    void NormalizeVector2(sf::Vector2<T>& Vector);

#pragma endregion

#pragma region TEMPLATED FUNCTION DEFINITIONS

    // Vector2

    template<typename T>
    float GetVector2Length(sf::Vector2<T> Vector)
    {
        return sqrt(pow(Vector.x, 2) + pow(Vector.y, 2));
    }

    template<typename T>
    void ScaleVector2(sf::Vector2<T>& Vector, float Amount)
    {
        Vector *= Amount;
    }

    template<typename T>
    void NormalizeVector2(sf::Vector2<T>& Vector)
    {
        const float length = GetVector2Length<T>(Vector);
        if (length == 0.f)
        {
            return;
        }

        ScaleVector2<T>(Vector, 1.f / length);
    }
#pragma endregion
}
#endif
