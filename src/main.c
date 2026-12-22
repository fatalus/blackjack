#include "blackjack.h"

int main(void) {
  Game game = {0};
  
  // Game setup
  setupGame(&game);

  printf("First card is: \n");
  printCard(game.deck[0]);

  return 0;
}
