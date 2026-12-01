#include <stdio.h>
#include "score.h"
#include "game.h"
#include "log.h"

void calculateScore(void)
{
    int team, points;
    char msg[100];

    printf("\nTricks: Player 1 & 3 = %d, Player 2 & 4 = %d\n", tricksWon[0], tricksWon[1]);

    // 4 - 4 draw: nobody scores, next hand gets 1 extra point 
    if (tricksWon[0] == tricksWon[1]) {
        extraPoints++;
        printf("Draw! Next hand is worth %d extra point(s).\n", extraPoints);
        sprintf(msg, "Hand drawn, extra points = %d", extraPoints);
        writeLog(msg);
        return;
    }

    if (tricksWon[0] > tricksWon[1])
        team = 0;
    else
        team = 1;

    if (tricksWon[team] == 8)
        points = 2;
    else
        points = 1;

    points = points + extraPoints;
    extraPoints = 0;
    score[team] = score[team] + points;

    printf("Player %d & %d won the hand and get %d point(s).\n", team + 1, team + 3, points);
    sprintf(msg, "Team %d won the hand, points = %d, score is %d - %d",
            team + 1, points, score[0], score[1]);
    writeLog(msg);
}

// returns 0 or 1 for the winning team, -1 if the game is not over 
int gameWinner(void)
{
    if (score[0] >= 10)
        return 0;
    if (score[1] >= 10)
        return 1;
    return -1;
}
