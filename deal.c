#include "deal.h"
#include "deck.h"
#include "game.h"

void dealFirstFour(int deck[])
{
    int p, k, pos = 0; //p=player,k=loop counter,pos=position

    for (p = 0; p < 4; p++)
        cardsLeft[p] = 0;
    tricksWon[0] = 0;
    tricksWon[1] = 0;

    for (k = 0; k < 4; k++) {
        for (p = 0; p < 4; p++) {
            hands[p][cardsLeft[p]] = deck[pos];
            cardsLeft[p]++;
            pos++;
        }
    }

    for (p = 0; p < 4; p++)
        sortHand(p);
}

void dealLastFour(int deck[])
{
    int p, k, pos = 16;

    for (k = 0; k < 4; k++) {
        for (p = 0; p < 4; p++) {
            hands[p][cardsLeft[p]] = deck[pos];
            cardsLeft[p]++;
            pos++;
        }
    }

    for (p = 0; p < 4; p++)
        sortHand(p);
}

