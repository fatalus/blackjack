#include "game.h"
#include "card.h"
#include "utils.h"

int main(int argc, char *argv[]) {
  Game game = {0};
  handleArguments(argc, argv, &game);
  
  setupGame(&game);

  for (int i = 0; i < game.player_count; i++) {
    printf("Player %d: %s\n", i + 1, game.players[i].name);
    printf("Balance: %d\n", game.players[i].balance);
    printf("Hand score: %d\n", game.players[i].hand.score);
    printf("Cards:\n");
    for (int j = 0; j < game.players[i].hand.card_count; j++) {
      displayAsciiCard(game.players[i].hand.cards[j]);
    }
    printf("\n");
  }

  return 0;
}
