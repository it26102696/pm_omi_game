#include <stdio.h>
#include "trick.h"
#include "deck.h"
#include "game.h"
#include "human.h"
#include "computer.h"
#include "display_card.h"
#include "file.h"
#include "log.h"

// does player p have any card of this suit?
int hasSuit(int p, int suit)
{
    int i;
    for (i = 0; i < cardsLeft[p]; i++) {
        if (getSuit(hands[p][i]) == suit)
            return 1;
    }
    return 0;
}

// must follow suit if the player has that suit 
int isLegal(int p, int pos, int leadSuit)
{
    if (leadSuit == -1)
        return 1;
    if (getSuit(hands[p][pos]) == leadSuit)
        return 1;
    if (hasSuit(p, leadSuit))
        return 0;
    return 1;
}

// does card beat the other card? 
int beats(int card, int other)
{
    if (getSuit(card) == getSuit(other))
        return getRank(card) > getRank(other);
    if (getSuit(card) == trump)
        return 1;
    return 0;
}

// position on the table of the card that is winning now 
int whoIsWinning(void)
{
    int i, best = 0;
    for (i = 1; i < tableCount; i++) {
        if (beats(table[i], table[best]))
            best = i;
    }
    return best;
}

int playTrick(int leader)
{
    int i, p, pos, card, leadSuit = -1, w, winner;
    char msg[100];

    tableCount = 0;

    for (i = 0; i < 4; i++) {
        p = (leader + i) % 4;

        if (p == 0)
            pos = humanPlay(leadSuit);
        else
            pos = computerPlay(p, leadSuit);

        card = hands[p][pos];
        removeCard(p, pos);

        if (p == 2)
            savePartnerCards();

        if (i == 0)
            leadSuit = getSuit(card);

        table[tableCount] = card;
        tablePlayer[tableCount] = p;
        tableCount++;

        printf("  %s played ", playerName(p));
        showCard(card);
        printf("\n");

        sprintf(msg, "%s played %s of %s", playerName(p),
                rankSymbols[getRank(card)], suitLetters[getSuit(card)]);
        writeLog(msg);
    }

    w = whoIsWinning();
    winner = tablePlayer[w];
    tricksWon[winner % 2]++;

    printf("  >> %s won the trick\n", playerName(winner));
    sprintf(msg, "%s won the trick", playerName(winner));
    writeLog(msg);

    return winner;
}
