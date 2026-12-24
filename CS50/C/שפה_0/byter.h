#include <stdio.h>
#include <stdbool.h>

void byteme(bool byte[], int len, int pointer)
{
    for (int i = 0; i < len; i++)
    {
        if (i < (pointer))
        {
            byte[i] = false;
        }
        else
        {
            byte[i] = true;
        }
    }
}