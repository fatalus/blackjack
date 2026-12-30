#include "blackjack.h"

#pragma once

#ifndef GAME_H
#define GAME_H

void setupGame(Game *game);
void playerTurn(Game *game, Player *player);
void dealerTurn(Game *game);
void placeBets(Game *game);
void payWinner(Game *game, Player winner);

int calculateScore(Hand *hand);

Player determineWinner(Game *game);

#endif