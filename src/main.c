#include "game.h"
#include "card.h"
#include "utils.h"

int main(int argc, char *argv[]) {
  Game game = {0};
  handleArguments(argc, argv, &game);

  setupGame(&game);

  // gameloop
  while (1) {
    placeBets(&game);
    for (int i = 0; i < game.player_count; i++)
    {
      playerTurn(&game, &game.players[i]);
    }
    dealerTurn(&game);
    Player winner = determineWinner(&game);
    payWinner(&game, winner);

    printf("\nDo you want to play another round? (y/n): ");
    char choice;
    scanf(" %c", &choice);
    if (choice == 'n' || choice == 'N') {
      break;
    } else if (game.deck_position < CARD_COUNT) {
      for (int i = 0; i < game.player_count; i++) {
        game.players[i].hand.card_count = 2;
        game.players[i].hand.score = 0;
        game.players[i].hand.is_busted = 0;
        game.players[i].hand.is_standing = 0;

        for (int j = 0; j < 2; j++) {
          Card card = drawCard(game.deck, &game.deck_position);
          game.players[i].hand.cards[j] = card;
        }

        game.players[i].hand.score = calculateScore(&game.players[i].hand);
      }
    }
  }

  return 0;
}
