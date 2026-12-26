#include "card.h"

void createDeck(Card deck[CARD_COUNT]) {
  int index = 0;

  for (int suit = 0; suit < 4; suit++) {
    for (int value = 2; value <= 14; value++) {
      deck[index].value = value;
      deck[index].suit = suit;
      index++;
    }
  }
}

void shuffleDeck(Card deck[CARD_COUNT]) {
  for (int i = CARD_COUNT - 1; i > 0; i--) {
    int j = rand() % (i + 1);

    Card temp = deck[i];

    deck[i] = deck[j];
    deck[j] = temp;
  }
}

Card drawCard(Card deck[CARD_COUNT]) {
  Card card;
  for (int i = 0; i < CARD_COUNT; i++) {
    // suit 5 meaning invalid suid aka. it is already drawn
    if (deck[i].value != 0 && deck[i].suit != 5) {
      card = deck[i];
      deck[i].value = 0;
      deck[i].suit = 5; // remove from arr
      break;
    }
  }

  return card;
}

void printCard(Card card) {
  char *suitNames[] = {"Herz", "Karo", "Pike", "Kreuz"};
  char *valueNames[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Bube", "Dame", "König", "Ass"};

  printf("Card: %s of %s\n", valueNames[card.value - 2], suitNames[card.suit]);
}

void displayAsciiCard(Card card) {
  char *suitSymbols[] = {"♥", "♦", "♠", "♣"};
  char *valueNames[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

  printf("┌─────────┐\n");
  printf("│%2s       │\n", valueNames[card.value - 2]);
  printf("│         │\n");
  printf("│    %s    │\n", suitSymbols[card.suit]);
  printf("│         │\n");
  printf("│       %2s│\n", valueNames[card.value - 2]);
  printf("└─────────┘\n");
}

// TODO: https://www.asciiart.eu/miscellaneous/playing-cards to display cards
// perhaps
