#include <stdio.h>
#include "file.h"
#include "game.h"
#include "log.h"

// the partner's cards are kept in this file 

void savePartnerCards(void)
{
    int i;
    FILE *f = fopen("partner_cards.txt", "w");

    if (f == NULL) {
        printf("Cannot open partner_cards.txt\n");
        return;
    }

    fprintf(f, "%d\n", cardsLeft[2]);
    for (i = 0; i < cardsLeft[2]; i++)
        fprintf(f, "%d\n", hands[2][i]);

    fclose(f);
    writeLog("Partner cards file updated");
}

void loadPartnerCards(void)
{
    int i, n, temp[8];
    FILE *f = fopen("partner_cards.txt", "r");

    if (f == NULL)
        return;

    if (fscanf(f, "%d", &n) != 1 || n < 0 || n > 8) {
        fclose(f);
        return;
    }
    for (i = 0; i < n; i++) {
        if (fscanf(f, "%d", &temp[i]) != 1) {
            fclose(f);
            return;
        }
    }
    fclose(f);

    for (i = 0; i < n; i++)
        hands[2][i] = temp[i];
    cardsLeft[2] = n;
}
