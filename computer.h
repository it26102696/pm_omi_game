#ifndef COMPUTER_H
#define COMPUTER_H

int computerPlay(int p,int leadSuit);

//helper functions ussed by partner.c and opponent.c
int cardPower(int card);
int lowestLegal(int p, int leadSuit);
int lowestWinner(int p, int leadSuit);
int findAce(int p);
int highestTrump(int p);

#endif
