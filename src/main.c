#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int pullCard(void);

int main(void) {
  int player = 0;
  int bank = 0;
  char entered_value;

  srand((unsigned int)time(NULL));

  printf("=== BLACK JACK ===\n\n");

  // Player pulls 2 cards initially
  player += pullCard();
  player += pullCard();

  // Dealer
  bank += pullCard();

  while (player <= 21) {
    printf("Weitere Karte? (j/n): ");
    scanf(" %c", &entered_value);

    if (entered_value != 'j' && entered_value != 'J')
      break;

    player += pullCard();
  }

  /* Spieler über 21: sofort verloren */
  if (player > 21) {
    printf("Du hast mehr als 21 und verlierst!\n");
    return 0;
  }

  /* Bank zieht, bis sie mindestens 17 hat */
  printf("\nDie Bank zieht:\n");
  while (bank < 17) {
    bank += pullCard();
  }

  if (bank > 21 || player > bank)
    printf("Du hast gewonnen!\n");
  else
    printf("Die Bank gewinnt!\n");

  return 0;
}

int pullCard(void) {
  const char *names[13] = {"2", "3",  "4",    "5",    "6",      "7",  "8",
                           "9", "10", "Bube", "Dame", "Koenig", "Ass"};
  const int values[13] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};

  int id = rand() % 13;
  printf("  Karte: %s (Wert %d)\n", names[id], values[id]);
  return values[id];
}
