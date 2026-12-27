#include "game.h"
#include "card.h"

void setupGame(Game *game) {
    printf("\e[1;1H\e[2J"); // clears screen
    printf("\n");
    srand((unsigned int)time(NULL));

    createDeck(game->deck);
    shuffleDeck(game->deck);
    game->deck_position = 0;

    printMessage("Welcome to Blackjack!");

    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter name for player %d (or leave empty to finish): ", i + 1);
        fgets(game->players[i].name, sizeof(game->players[i].name), stdin);

        size_t len = strlen(game->players[i].name);
        if (len > 0 && game->players[i].name[len - 1] == '\n') {
            game->players[i].name[len - 1] = '\0';
            game->players[i].balance = INITIAL_BALANCE;
        }

        if (strlen(game->players[i].name) == 0) {
            break; // dont add empty players
        }

        for (int j = 0; j < 2; j++) {
            Card card = drawCard(game->deck, &game->deck_position);
            game->players[i].hand.cards[j] = card;

            game->players[i].hand.score += (card.value > 10) ? 10 : card.value; // face cards are worth 10
        }

        game->players[i].hand.card_count = 2;

        game->player_count++;
    }


    Player *dealer = &game->dealer;
    dealer->is_dealer = 1;
    strcpy(dealer->name, "Dealer");
    dealer->hand.card_count = 2;

    for (int i = 0; i < 2; i++) {
        Card card = drawCard(game->deck, &game->deck_position);
        dealer->hand.cards[i] = card;

        dealer->hand.score += (card.value > 10) ? 10 : card.value; // face cards are worth 10
    }
}

void printMessage(const char *message) {
    int columns = getenv("COLUMNS") ? atoi(getenv("COLUMNS")) : 80;
    int message_length = strlen(message);

    printf("┌");
    for (int i = 0; i < columns - 2; i++) {
        printf("-");
    }
    printf("┐\n");
    
    if (message_length < columns - 2) {
        int padding = (columns - 2 - message_length) / 2;
        printf("|");
        for (int i = 0; i < padding; i++) {
            printf(" ");
        }
        printf("%s", message);
        for (int i = 0; i < padding; i++) {
            printf(" ");
        }
        if ((columns - 2 - message_length) % 2 != 0) {
            printf(" ");
        }
        printf("|\n");
    } else {
        printf("| %s |\n", message);
    }
    
    printf("└");
    for (int i = 0; i < columns - 2; i++) {
        printf("-");
    }
    printf("┘\n");
}