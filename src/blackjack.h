#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#ifndef BLACKJACK_H
#define BLACKJACK_H

#define CARD_COUNT 52
#define MAX_HAND_CARDS 12
#define MAX_PLAYERS 4

typedef struct {
  int value;
  int suit; // 0 => Herz; 1 => Karo; 2 => Pike; 3 => Kreuz;
  char name[12];
} Card;

typedef struct {
  Card cards[MAX_HAND_CARDS];
  int card_count;
  int score;
  int is_standing;
  int is_busted;
} Hand;

typedef struct {
  char name[32];
  Hand hand;
  int balance;
  int bet;
  int is_dealer;
} Player;

typedef struct {
  Card deck[CARD_COUNT];
  int deck_position;

  Player players[MAX_PLAYERS];
  Player dealer;

  int player_count;
} Game;

// Card actions:
void createDeck(Card deck[CARD_COUNT]);
void shuffleDeck(Card deck[CARD_COUNT]);
void printCard(Card card);

Card drawCard(Card deck[CARD_COUNT]);

// game
void setupGame(Game *game);
void printMessage(const char *message);
#endif
