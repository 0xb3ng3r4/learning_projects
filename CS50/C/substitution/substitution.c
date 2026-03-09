#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// create func
void encrypt(char str[], string sub);
int main(int argc, string argv[])
{
    int x = 0;
    // repromt user if key not 26 chars
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }
    string key = argv[1];
    int kl = strlen(key);

    if (kl != 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }
    bool encountered[26] = {false};

    for (int i = 0; i < kl; i++)
    {
        if (!isalpha(key[i]))
        {
            printf("Key must contain only alphabetical characters.\n");
            return 1;
        }
        int index = tolower(key[i]) - 'a';
        if (encountered[index])
        {
            printf("Key must not contain duplicate characters.\n");
            return 1;
        }
        encountered[index] = true;
    }

    for (int j = x + 1; j < kl; j++)
    {
        if (key[j] == key[x])
        {
            printf("Key must not contain duplicate characters.\n");
            return 1;
        }
    }

    // promt for plaintext:
    string ptex = get_string("plaintext: ");

    encrypt(ptex, key);

    // print ciphertext:
    printf("ciphertext: %s", ptex);
    printf("\n");
}

void encrypt(char str[], string sub)
{

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (isalpha(str[i]))
        {
            if (islower(str[i]))
            {
                int nu = str[i] - 'a';
                str[i] = sub[nu];
                str[i] = tolower(str[i]);
            }
            else if (isupper(str[i]))
            {
                int nu = str[i] - 'A';
                str[i] = sub[nu];
                str[i] = toupper(str[i]);
            }
        }
    }
}