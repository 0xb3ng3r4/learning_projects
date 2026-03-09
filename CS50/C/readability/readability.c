#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>

bool punc(char tex);
int readl(char text[]);
int main(void)
{
    int gl;
    // promt user for text
    string text = get_string("Text: ");

    gl = readl(text);

    if (gl > 16)
    {
        printf("Grade 16+");
    }
    else if (gl < 1)
    {
        printf("Before Grade 1");
    }
    else
    {
        printf("Grade %i", gl);
    }
    printf("\n");
}

int readl(char text[])
{
    // calculate letters, words, sentences.
    float le = 0;
    float se = 0;
    float wo = 1;

    for (int x = 0; text[x] != '\0'; x++)
    {
        text[x] = tolower(text[x]);
    }

    for (int i = 0; text[i] != '\0'; i++)
    {
        if (isalpha(text[i]))
        {
            le++;
        }
        else if (text[i] == ' ')
        {
            wo++;
        }
        else if (punc(text[i]))
        {
            se++;
        }
    }

    // calculate L
    float L = (le / wo) * 100;

    // calculate S
    float S = (se / wo) * 100;

    int gl = (int) round(0.0588 * L - 0.296 * S - 15.8);

    return (int) gl;
}

bool punc(char tex)
{
    if (tex == '!' || tex == '?' || tex == '.')
    {
        return true;
    }
    else
    {
        return false;
    }
}
