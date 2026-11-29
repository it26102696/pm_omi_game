#ifndef DECK_H
#define DECK_H

void createDeck (int deck[]);
int getSuit(int card);
int getRank(int card);
void sortHand(int p);
void removeCard(int p, int pos);
#endif

