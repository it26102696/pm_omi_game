#include <stdio.h>
#include "trump.h"
#include "deck.h"
#include "game.h"
#include "human.h"
#include "display_card.h"

int chooseTrump(int p)
{
    int i, s, best; //s =suit
    int points[4] = {0, 0, 0, 0};

    if (p == 0) {
        printf("\nYou choose the trump. Your first 4 cards:\n");
        showHand(0);
        printf("  1) Clubs   2) Diamonds   3) Hearts   4) Spades\n");
        /* you type 1 to 4, but the suit numbers in the program are 0 to 3 */
        return readNumber("Choose trump (1-4): ", 1, 4) - 1;
    }

    /* computer: count cards of each suit, Queen, King and Ace give extra points */
    for (i = 0; i < cardsLeft[p]; i++) {
        s = getSuit(hands[p][i]);
        points[s] = points[s] + 2;
        if (getRank(hands[p][i]) >= 12)
            points[s] = points[s] + 1;
    }

    best = 0;
    for (s = 1; s < 4; s++) {
        if (points[s] > points[best])
            best = s;
    }
    return best;
}

