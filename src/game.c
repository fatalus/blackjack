#include "game.h"
#include "card.h"
#include "utils.h"

void setupGame(Game *game) {
    clearScreen();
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
        }
        game->players[i].hand.card_count = 2;
        game->players[i].hand.score = calculateScore(&game->players[i].hand);

        game->player_count++;
    }


    Player *dealer = &game->dealer;
    dealer->is_dealer = 1;
    strcpy(dealer->name, "Dealer");
    dealer->hand.card_count = 2;

    for (int i = 0; i < 2; i++) {
        Card card = drawCard(game->deck, &game->deck_position);
        dealer->hand.cards[i] = card;
    }

    dealer->hand.score = calculateScore(&dealer->hand);
}

void playerTurn(Game *game, Player *player) {
    while (!player->hand.is_standing && !player->hand.is_busted) {
        clearScreen();

        printf("\nDealer's hand:\n");
        displayAsciiCard(game->dealer.hand.cards[0]);
        printf("Hidden card\n\n");

        printf("\n%s's hand:\n", player->name);
        for (int i = 0; i < player->hand.card_count; i++) {
            displayAsciiCard(player->hand.cards[i]);
        }
        printf("\n%s's turn. Current score: %d\n", player->name, player->hand.score);
        printf("Choose an action: (h)it or (s)tand: ");
        
        char action;
        scanf(" %c", &action);

        if (action == 'h') {
            Card card = drawCard(game->deck, &game->deck_position);
            player->hand.cards[player->hand.card_count++] = card;

            player->hand.score = calculateScore(&player->hand);

            printf("%s drew a card: \n", player->name);
            displayAsciiCard(card);
            printf("New score: %d\n", player->hand.score);

            if (player->hand.score > 21) {
                player->hand.is_busted = 1;
                printf("%s busted!\n", player->name);
            }
        } else if (action == 's') {
            player->hand.is_standing = 1;
            printf("%s stands with a score of %d.\n", player->name, player->hand.score);
        } else {
            printf("Invalid action. Please choose 'h' or 's'.\n");
        }
    }
}

void dealerTurn(Game *game) {
    Player *dealer = &game->dealer;

    printf("\nDealer's turn. Current score: %d\n", dealer->hand.score);

    while (dealer->hand.score < 17) {
        Card card = drawCard(game->deck, &game->deck_position);
        dealer->hand.cards[dealer->hand.card_count++] = card;

        dealer->hand.score = calculateScore(&dealer->hand);

        printf("Dealer drew a card: \n");

        char debug_message[100];
        snprintf(debug_message, sizeof(debug_message), "Dealer drew a card: %s of %s", card.name, (card.suit == 0) ? "Herz" : (card.suit == 1) ? "Karo" : (card.suit == 2) ? "Pike" : "Kreuz");
        debugPrint(debug_message, game);
    }

    if (dealer->hand.score > 21) {
        dealer->hand.is_busted = 1;
        printf("Dealer busted!\n");
    } else {
        dealer->hand.is_standing = 1;
        printf("Dealer stands with a score of %d.\n", dealer->hand.score);
    }
}

int calculateScore(Hand *hand) {
    int score = 0;
    int ace_count = 0;

    for (int i = 0; i < hand->card_count; i++) {
        Card card = hand->cards[i];

        if (card.value > 10) {
            score += 10;
        } else if (card.value == 14) {
            ace_count++;
            score += 11; // for now
        } else {
            score += card.value;
        }
    }

    while (score > 21 && ace_count > 0) {
        score -= 10; // count Ace as 1 instead of 11
        ace_count--;
    }

    return score;
}

Player determineWinner(Game *game) {
    Player *dealer = &game->dealer;
    Player winner = {0};
    int highest_score = 0;

    for (int i = 0; i < game->player_count; i++) {
        Player *player = &game->players[i];

        if (!player->hand.is_busted && player->hand.score > highest_score) {
            highest_score = player->hand.score;
            winner = *player;
        }
    }

    if (!dealer->hand.is_busted && dealer->hand.score > highest_score) {
        winner = *dealer;
    }

    return winner;
}

void placeBets(Game *game) {
    for (int i = 0; i < game->player_count; i++) {
        Player *player = &game->players[i];

        int bet = 0;
        while (1) {
            printf("%s, enter your bet (balance: %d): ", player->name, player->balance);
            scanf("%d", &bet);

            if (bet > 0 && bet <= player->balance) {
                break;
            } else {
                printf("Invalid bet. Please enter a valid bet.\n");
            }
        }

        player->bet = bet;
        player->balance -= bet;
    }
}

void payWinner(Game *game, Player winner) {
    if (winner.is_dealer) {
        printf("Dealer wins!\n");
        return;
    }

    for (int i = 0; i < game->player_count; i++) {
        Player *player = &game->players[i];

        if (strcmp(player->name, winner.name) == 0) {
            player->balance += player->bet * 2; // payout is 2x the bet
            printf("%s wins and now has a balance of %d!\n", player->name, player->balance);
            return;
        }
    }
}