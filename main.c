#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "deck.h"
#include "shuffle.h"
#include "deal.h"
#include "trump.h"
#include "display_card.h"
#include "trick.h"
#include "score.h"
#include "file.h"
#include "log.h"

int hands[4][8];
int cardsLeft[4];
int trump;
int trumpCaller;
int dealer;
int tricksWon[2];
int score[2];
int extraPoints;

int table[4];
int tablePlayer[4];
int tableCount;

void playHand(void)
{
    int deck[32];
    int leader, t;
    char msg[100];

    createDeck(deck);
    shuffleDeck(deck);

    printf("\nDealer is %s\n", playerName(dealer));
    sprintf(msg, "New hand, dealer is %s", playerName(dealer));
    writeLog(msg);

    /* first 4 cards each */
    dealFirstFour(deck);

    /* the player after the dealer chooses trump */
    trumpCaller = (dealer + 1) % 4;
    trump = chooseTrump(trumpCaller);
    printf("\n%s chose %s as trump\n", playerName(trumpCaller), suitLetters[trump]);
    sprintf(msg, "%s chose %s as trump", playerName(trumpCaller), suitLetters[trump]);
    writeLog(msg);

    /* last 4 cards each */
    dealLastFour(deck);
    savePartnerCards();

    /* 8 tricks, the winner of a trick starts the next one */
    leader = trumpCaller;
    for (t = 1; t <= 8; t++) {
        printf("\n=== Trick %d ===\n", t);
        leader = playTrick(leader);
    }

    calculateScore();
    dealer = (dealer + 1) % 4;
}

int main(void)
{
    srand(time(NULL));
    openLog();

    printf("==== OMI CARD GAME ====\n");
    printf("You (Player 1) and Player 3 against Player 2 and Player 4.\n");
    printf("Follow the suit if you can. First team to 10 points wins.\n");
    printf("Cards: 7 8 9 10 J Q K A   Suits: C = Clubs, D = Diamonds, H = Hearts, S = Spades\n");
    printf("Example: 10H = 10 of Hearts, QS = Queen of Spades, AD = Ace of Diamonds\n");

    score[0] = 0;
    score[1] = 0;
    extraPoints = 0;
    dealer = rand() % 4;

    while (gameWinner() == -1) {
        playHand();
        showScore();
    }

    if (gameWinner() == 0)
        printf("\nYou and player 3 (your partner) won the game!\n");
    else
        printf("\nPlayer 2 and Player 4 won the game.\n");
    writeLog("Game over");

    closeLog();
    return 0;
}
