#include "utils.h"

void handleArguments(int argc, char *argv[], Game *game) {
    game->settings.debug = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--debug") == 0) {
            game->settings.debug = 1;
            break;
        }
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

void debugPrint(const char *message, Game *game) {
    if (game->settings.debug) {
        printf("[DEBUG] %s\n", message);
    }
}

void clearScreen() {
    printf("\e[1;1H\e[2J");
}