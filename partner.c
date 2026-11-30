#include "partner.h"
#include "computer.h"
#include "trick.h"
#include "game.h"
#include "file.h"

int partnerPlay(int p, int leadSuit)
{
    int pos, w;

    /* read the partner's cards from the file */
    loadPartnerCards();

    /* partner is leading the trick */
    if (tableCount == 0) {
        pos = findAce(p);
        if (pos != -1)
            return pos;

        /* our team chose the trump, so bring out the trump cards */
        if (trumpCaller % 2 == p % 2) {
            pos = highestTrump(p);
            if (pos != -1)
                return pos;
        }
        return lowestLegal(p, leadSuit);
    }

    /* if our team is already winning, play the lowest card */
    w = whoIsWinning();
    if (tablePlayer[w] % 2 == p % 2)
        return lowestLegal(p, leadSuit);

    /* try to win, otherwise throw the lowest card */
    pos = lowestWinner(p, leadSuit);
    if (pos != -1)
        return pos;
    return lowestLegal(p, leadSuit);
}
