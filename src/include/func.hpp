#include <iostream>
#include <random>
#include <ctime>
#include <cstdlib>

#pragma once 

constexpr int width = 32;
constexpr int height = 84;

extern bool game[width][height];
extern bool backgame[width][height];

bool random_bool();
void generateGame();
int countNeighbours(int c, int u);
void doStep();
void clear_console();
void my_delay();