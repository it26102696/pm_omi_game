#include <stdio.h>
#include <stdlib.h>
#include "human.h"
#include "deck.h"
#include "game.h"
#include "display_card.h"
#include "trick.h"
#include "log.h"

int readNumber(char *prompt, int min, int max)
{
    char line[50];
    int x;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, 50, stdin) == NULL) {
            printf("\nInput ended. Bye!\n");
            closeLog();
            exit(0);
        }
        if (sscanf(line, "%d", &x) == 1 && x >= min && x <= max)
            return x;
        printf("Wrong input. Enter a number from %d to %d.\n", min, max);
    }
}

int humanPlay(int leadSuit)
{
    int i, choice;
    char prompt[50];

    printf("\nTrump is %s\n", suitLetters[trump]);

    if (tableCount > 0) {
        printf("Cards on the table:\n");
        for (i = 0; i < tableCount; i++) {
            printf("  %s: ", playerName(tablePlayer[i]));
            showCard(table[i]);
            printf("\n");
        }
    }

    printf("Your cards:\n");
    showHand(0);

    sprintf(prompt, "Choose a card (1-%d): ", cardsLeft[0]);

    while (1) {
        choice = readNumber(prompt, 1, cardsLeft[0]) - 1;
        if (isLegal(0, choice, leadSuit))
            return choice;
        printf("You must follow suit! Play a card of suit %s.\n", suitLetters[leadSuit]);
    }
}

