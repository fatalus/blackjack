#include "game.h"
#include "card.h"

int main(void) {
  Game game = {0};
  
  setupGame(&game);

  printf("First card is: \n");
  printCard(game.deck[0]);

  return 0;
}
