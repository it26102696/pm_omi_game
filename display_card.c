#include <stdio.h>
#include "display_card.h"
#include "deck.h"
#include "game.h"

/* suitLetters 0 = C (Clubs), 1 = D (Diamonds), 2 = H (Hearts), 3 = S (Spades) */
char *suitNames[4] = {"Clubs", "Diamonds", "Hearts", "Spades"};

/* rankSymbols[7] = "7" ... rankSymbols[10] = "10", then J, Q, K, A
   (the first 7 places are not used, because the lowest rank is 7) */
char *rankSymbols[15] = {"", "", "", "", "", "", "","7", "8", "9", "10", "J", "Q", "K", "A"};

char *playerName(int p)
{
    if (p == 0) return "Player 1 (You)";
    if (p == 1) return "Player 2";
    if (p == 2) return "Player 3 (Partner)";
    return "Player 4";
}

void showCard(int card)
{
    printf("%s of %s", rankSymbols[getRank(card)], suitLetters[getSuit(card)]);
}

void showHand(int p)
{
    int i;
    for (i = 0; i < cardsLeft[p]; i++) {
        printf("  %d) ", i + 1);
        showCard(hands[p][i]);
        printf("\n");
    }
}

void showScore(void)
{
    printf("\n----- SCORE -----\n");
    printf("Player 1 & 3 : %d\n", score[0]);
    printf("Player 2 & 4 : %d\n", score[1]);
    printf("-----------------\n");
}

