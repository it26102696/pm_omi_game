#include<stdlib.h>// use to library random,malloc,srand things
#include"shuffle.h"
void shuffleDeck (int deck[])
{
	int i;
	int j;
	int temp;//temperory
	for (i = 31; i > 0; i = i -1) 
	{    
		j = rand() % (i +1);
		temp = deck[i];
		deck[i] = deck[j];
		deck[j] = temp;
	}
}
