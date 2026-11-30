#include "computer.h"
#include "deck.h"
#include "game.h"
#include "trick.h"
#include "partner.h"
#include "opponent.h"

/* Player 3 is the partner, Player 2 and 4 are the opponents */
int computerPlay(int p, int leadSuit)
{
    if (p == 2)
        return partnerPlay(p, leadSuit);
    return opponentPlay(p, leadSuit);
}

/* trump cards are stronger than other cards */
int cardPower(int card)
{
    int power = getRank(card);
    if (getSuit(card) == trump)
        power = power + 10;
    return power;
}

/* weakest card the player is allowed to play */
int lowestLegal(int p, int leadSuit)
{
    int i, best = -1;
    for (i = 0; i < cardsLeft[p]; i++) {
        if (isLegal(p, i, leadSuit)) {
            if (best == -1 || cardPower(hands[p][i]) < cardPower(hands[p][best]))
                best = i;
        }
    }
    return best;
}

/* weakest card that can win the trick, -1 if there is none */
int lowestWinner(int p, int leadSuit)
{
    int i, best = -1;
    int winningCard = table[whoIsWinning()];

    for (i = 0; i < cardsLeft[p]; i++) {
        if (isLegal(p, i, leadSuit) && beats(hands[p][i], winningCard)) {
            if (best == -1 || cardPower(hands[p][i]) < cardPower(hands[p][best]))
                best = i;
        }
    }
    return best;
}

/* position of an Ace that is not trump, -1 if none */
int findAce(int p)
{
    int i;
    for (i = 0; i < cardsLeft[p]; i++) {
        if (getRank(hands[p][i]) == 14 && getSuit(hands[p][i]) != trump)
            return i;
    }
    return -1;
}

/* position of the highest trump card, -1 if none */
int highestTrump(int p)
{
    int i, best = -1;
    for (i = 0; i < cardsLeft[p]; i++) {
        if (getSuit(hands[p][i]) == trump) {
            if (best == -1 || getRank(hands[p][i]) > getRank(hands[p][best]))
                best = i;
        }
    }
    return best;
}
