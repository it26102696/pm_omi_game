#ifndef DISPLAY_CARD_H
#define DISPLAY_CARD_H

extern char *suitLetters[4];
extern char *rankSymbols[15];

char *playerName(int p);
void showCard(int card);
void showHand(int p);
void showScore(void);

#endif
