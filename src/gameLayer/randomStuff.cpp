#include "randomStuff.h"
#include <iostream>
#include <random>
#include <cstdint>
#include <cmath>


void foo()
{
    std::ranlux24_base rng( std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 100);
    int result = dist(rng);
    std::cout << result;
}


float getRandomFloat(std::ranlux24_base &rng, float min, float max)
{
    std::uniform_real_distribution<float> dist(min, max);
    return dist(rng);
}
int getRandomInt(std::ranlux24_base &rng, int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}
bool getRandomChance(std::ranlux24_base &rng, float chance)
{
    float dice = getRandomFloat(rng, 0.0, 1.0);
    return dice <= chance;
}

int getBlockVariation(int x, int y)
{
    uint32_t hash = static_cast<uint32_t>(x) * 73856093u
                  ^ static_cast<uint32_t>(y) * 19349663u;

    return hash % 4;
}
float getCoordinateRandom(int x, int y, int seed)
{
    return hashCoordinates(x, y, seed) / 4294967295.0f;
}

#pragma region PerlinNoise
float lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

float fade(float t)
{
    return t * t * t * (t * (t * 6 - 15) + 10);
}
float getPerlinNoise(float x, float y, int seed)
{
    // Find the surrounding grid corners
    int x0 = std::floor(x);
    int y0 = std::floor(y);

    int x1 = x0 + 1;
    int y1 = y0 + 1;

    // Calculate interpolation weights
    float sx = fade(x - x0);
    float sy = fade(y - y0);

    // Calculate the influence of each corner
    float n00 = dotGridGradient(x0, y0, x, y, seed);
    float n10 = dotGridGradient(x1, y0, x, y, seed);
    float n01 = dotGridGradient(x0, y1, x, y, seed);
    float n11 = dotGridGradient(x1, y1, x, y, seed);

    // Interpolate horizontally
    float top = lerp(n00, n10, sx);
    float bottom = lerp(n01, n11, sx);

    // Interpolate vertically
    return lerp(top, bottom, sy);
}




uint32_t hashCoordinates(int x, int y, int seed)
{
    uint32_t hash = static_cast<uint32_t>(seed);

    hash ^= static_cast<uint32_t>(x) * 374761393u;
    hash ^= static_cast<uint32_t>(y) * 668265263u;

    hash = (hash ^ (hash >> 13)) * 1274126177u;

    return hash ^ (hash >> 16);
}

Vector2 getGradient(int x, int y, int seed)
{
    float angle = getCoordinateRandom(x, y, seed) * 2.0f * PI;

    return Vector2{
        std::cos(angle),
        std::sin(angle)
    };
}

float dotGridGradient(int ix, int iy, float x, float y, int seed)
{
    Vector2 gradient = getGradient(ix, iy, seed);

    float dx = x - ix;
    float dy = y - iy;

    return dx * gradient.x + dy * gradient.y;
}

#pragma endregion