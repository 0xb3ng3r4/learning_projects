// Write a function to replace vowels with numbers
// Get practice with strings
// Get practice with command line
// Get practice with switch

#include <cs50.h>
#include <stdio.h>
#include <string.h>

void vowln(char str[]);

int main(int argc, string argv[])
{
    string str;
    if (argc != 2)
    {
        do
        {
            str = get_string("Usage: ");
        }
        while (str == NULL || str[0] == '\0');
    }
    else
    {
        str = argv[1];
    }

    vowln(str);

    printf("Usage: %s\n", str);
}

void vowln(char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        switch (str[i])
        {
            case 'a':
            case 'A':
                str[i] = '6';
                break;

            case 'e':
            case 'E':
                str[i] = '3';
                break;

            case 'i':
            case 'I':
                str[i] = '1';
                break;

            case 'o':
            case 'O':
                str[i] = '0';

            default:
                break;
        }
    }
}