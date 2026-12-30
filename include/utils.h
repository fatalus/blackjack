#include "blackjack.h"

#pragma once

#ifndef UTILS_H
#define UTILS_H

void handleArguments(int argc, char *argv[], Game *game);
void printMessage(const char *message);
void debugPrint(const char *message, Game *game);
void clearScreen();

#endif