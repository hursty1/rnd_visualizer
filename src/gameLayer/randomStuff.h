#pragma once
#include <random>
#include <raylib.h>

void foo();

float getRandomFloat(std::ranlux24_base &rng, float min, float max);
int getRandomInt(std::ranlux24_base &rng, int min, int max);
bool getRandomChance(std::ranlux24_base &rng, float chance);
int getBlockVariation(int x, int y);
float getPerlinNoise(float x, float y, int seed);
float getCoordinateRandom(int x, int y, int seed);
uint32_t hashCoordinates(int x, int y, int seed);
Vector2 getGradient(int x, int y, int seed);
float dotGridGradient(int ix, int iy, float x, float y, int seed);
float lerp(float a, float b, float t);
float fade(float t);