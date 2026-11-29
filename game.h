#ifndef GAME_H
#define GAME_H

/* SUITS (numbers used in the program)
       0 = Clubs
       1 = Diamonds
       2 = Hearts
       3 = Spades

   RANKS (real card values)
       7, 8, 9, 10-normal values
       11 = Jack
       12 = Queen
       13 = King
       14 = Ace

   A card is stored as one number:  card = suit * 100 + rank
       example: 7 of Clubs     = 0 * 100 + 7  = 7
       example: Ace of Hearts  = 2 * 100 + 14 = 214
       example: 10 of Spades   = 3 * 100 + 10 = 310
   suit = card / 100      rank = card % 100

   players: 0 = Player 1 (human), 1 = Player 2, 2 = Player 3, 3 = Player 4
   team 0 = players 0 and 2, team 1 = players 1 and 3 */

extern int hands[4][8];
extern int cardsLeft[4];
extern int trump;
extern int trumpCaller;
extern int dealer;
extern int tricksWon[2];
extern int score[2];
extern int extraPoints;

extern int table[4];
extern int tablePlayer[4];
extern int tableCount;

#endif

