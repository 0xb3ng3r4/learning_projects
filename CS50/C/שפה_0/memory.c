#include <stdio.h>
#include "byter.h"

#define LEN 10
#define TRIES 5
#define POINT 7

bool bytes[LEN];
int min = 0;
int f = 0;
int max = LEN - 1;

int main(void)
{
    byteme(bytes, LEN, POINT);    
    int TriesLeft = TRIES - 1;
    int round = 1;
    printf("Rounds  F  max  min\n");
    printf("   %i   %i   %i   %i\n", round - 1, (max + min) / 2, max, min);
    while (TriesLeft > 0 && min <= max)
    {
        f = (max + min) / 2;
        if (bytes[f])
        {
            max = f - 1;
        }
        else
        {
            min = f + 1;
        }
        TriesLeft --;
        printf("   %i   %i   %i   %i\n", round, f, max, min);
        round ++;
    }
    while(!bytes[f])
    {
        f ++;
    }
    printf("In the data array of length %i, the data is being stored in location %i.\n", LEN, f);
}