#include "deck.h"
#include "game.h"

void createDeck(int deck[])
{
    int suit, rank, i = 0;

    /* suit 0 to 3 (0=Clubs, 1=Diamonds, 2=Hearts, 3=Spades) */
    for (suit = 0; suit <= 3; suit++) {
        /* rank 7 to 14 (7, 8, 9, 10, 11=J,12= Q,13= K,14= A) */
        for (rank = 7; rank <= 14; rank++) {
            deck[i] = suit * 100 + rank;
            i++;
        }
    }
}

int getSuit(int card)
{
    return card / 100;
}

int getRank(int card)
{
    return card % 100;
}

void sortHand(int p)
{
    int i, j, temp;
    for (i = 0; i < cardsLeft[p] - 1; i++) {
        for (j = 0; j < cardsLeft[p] - 1 - i; j++) {
            if (hands[p][j] > hands[p][j + 1]) {
                temp = hands[p][j];
                hands[p][j] = hands[p][j + 1];
                hands[p][j + 1] = temp;
            }
        }
    }
}

void removeCard(int p, int pos)
{
    int i;
    for (i = pos; i < cardsLeft[p] - 1; i++)
        hands[p][i] = hands[p][i + 1];
    cardsLeft[p]--;
}
