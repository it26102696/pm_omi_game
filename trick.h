#ifndef TRICK_H
#define TRICK_H
int hasSuit(int p, int suit);
int isLegal(int p, int pos, int leadSuit);
int beats(int card, int other);
int whoIsWinning(void);
int playTrick(int leader);
#endif
