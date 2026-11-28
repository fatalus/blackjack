#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CARD_COUNT 52

static const char *RANKS[13] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Bube", "Dame", "Koenig", "Ass"};
static const char *SUITS[4] = {"Herz", "Karo", "Pik", "Kreuz"};
static const int VALUES[13] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};

int deck[CARD_COUNT];
int next_card = 0;

int pullCard(void);
void shuffleDeck(void);
int cardValue(int card);
void printCard(int card);
