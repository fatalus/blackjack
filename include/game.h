#include "blackjack.h"

#pragma once

#ifndef GAME_H
#define GAME_H

void setupGame(Game *game);
void playerTurn(Game *game, Player *player);
void dealerTurn(Game *game);

int calculateScore(Hand *hand);

#endif