#include "blackjack.h"

#pragma once

#ifndef CARD_H
#define CARD_H

void createDeck(Card deck[CARD_COUNT]);
void shuffleDeck(Card deck[CARD_COUNT]);
void printCard(Card card);
void displayAsciiCard(Card card);

Card drawCard(Card deck[CARD_COUNT], int *deck_position);

#endif