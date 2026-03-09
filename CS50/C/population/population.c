#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int st;
    int en;
    long y = 0;
    int py;
    int pg;
    int pd;

    // TODO: Prompt for start size
    do
    {
        st = get_int("Start size: ");
    }
    while (st < 9);

    // TODO: Prompt for end size
    do
    {
        en = get_int("End size: ");
    }
    while (en < st);

    pg = st / 3;
    pd = st / 4;
    py = (pg - pd);

    // TODO: Calculate number of years until we reach threshold
    int population = st;
    while (population < en)
    {
        population += py;
        y++;
    }

    // TODO: Print number of years
    if (y < 1)
    {
        printf("Years: 0\n");
    }
    else
    {
        printf("Years: %li\n", y);
    }
}
