#include "blackjack.h"

int main(void) {
  int player = 0, bank = 0;
  int card, hidden_card;
  char entered_value;

  srand((unsigned int)time(NULL));
  shuffleDeck();

  printf("=== BLACK JACK ===\n\n");

  printf("Your cards:\n");
  card = pullCard();
  printCard(card);
  player += cardValue(card);

  card = pullCard();
  printCard(card);
  player += cardValue(card);

  printf("Your total: %d\n\n", player);

  printf("Bank's cards:\n");
  card = pullCard();
  printCard(card);
  bank += cardValue(card);

  hidden_card = pullCard();
  // no print

  while (player < 21) {
    printf("Do you want to draw another card? (y/n): ");
    scanf(" %c", &entered_value);

    if (entered_value == 'y' || entered_value == 'Y') {
      card = pullCard();
      printCard(card);
      player += cardValue(card);
      printf("Your total: %d\n\n", player);
    } else {
      break;
    }
  }

  printf("\nReveal:\n");
  printCard(hidden_card);
  printf("Bank's total: %d\n\n", bank);

  if (player > 21) {
    printf("You lost! Your total is over 21.\n");
    return 0;
  }

  while (bank < 17) {
    card = pullCard();
    printCard(card);
    bank += cardValue(card);
  }

  printf("You %d / Bank %d\n", player, bank);
  if (bank > 21 || player > bank) {
    printf("You won!\n");
  } else if (player < bank) {
    printf("You lost!\n");
  } else {
    printf("It's a tie!\n");
  }

  return 0;
}

int pullCard(void) {
  return deck[next_card++];
}

int cardValue(int card) {
  // durch 13 ergibt den Index des Kartenwertes, der rest ergibt das Deck
  return VALUES[card % 13];
}

void shuffleDeck(void)
{
  int i, j, tmp;

  for (i = 0; i < CARD_COUNT; i++)
    deck[i] = i;

  for (i = CARD_COUNT - 1; i > 0; i--)
  {
    j = rand() % (i + 1);
    tmp = deck[i];
    deck[i] = deck[j];
    deck[j] = tmp;
  }

  next_card = 0;
}

void printCard(int card) {
    printf("  %s %s (Wert %d)\n", SUITS[card / 13], RANKS[card % 13], cardValue(card));
}