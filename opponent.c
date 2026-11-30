#include "opponent.h"
#include "computer.h"
#include "trick.h"
#include "game.h"

int opponentPlay(int p, int leadSuit)
{
    int pos, w;

    /* leading the trick: play an Ace if we have one, else the lowest card */
    if (tableCount == 0) {
        pos = findAce(p);
        if (pos != -1)
            return pos;
        return lowestLegal(p, leadSuit);
    }

    /* if our teammate is winning, do not waste a good card */
    w = whoIsWinning();
    if (tablePlayer[w] % 2 == p % 2)
        return lowestLegal(p, leadSuit);

    pos = lowestWinner(p, leadSuit);
    if (pos != -1)
        return pos;
    return lowestLegal(p, leadSuit);
}
