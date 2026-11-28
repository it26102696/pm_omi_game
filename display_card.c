#include <stdio.h>
#include "display_card.h"

void displayCards(Card players[4][8], int player)
{
    char *ranks[] = {
        "7", "8", "9", "10", "J", "Q", "K", "A"
    };

    char *suits[] = {
        "Clubs", "Diamonds", "Hearts", "Spades"
    };

    printf("\nPlayer %d's Cards:\n", player);

    for (int i = 0; i < 8; i++)
    {
        printf("%d. %s of %s\n", i + 1,
               ranks[players[player - 1][i].rank],
               suits[players[player - 1][i].suit]);
    }
}
