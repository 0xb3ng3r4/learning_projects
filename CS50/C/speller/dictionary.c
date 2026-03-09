// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include "dictionary.h"
#include <stdlib.h>
#include <string.h>

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 143092;

// Hash table
node *table[N];

int wordcount;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    char *lword = malloc(strlen(word) + 1);
    if (lword == NULL)
    {
        return false;
    }
    strcpy(lword, word);
    for (int i = 0; lword[i] != '\0'; i++)
    {
        lword[i] = tolower(lword[i]);
    }
    int hashpls = hash(lword);
    if (table[hashpls] != NULL)
    {
        node *current = table[hashpls];
        while (current != NULL)
        {
        if (strcmp(current->word, lword) == 0)
        {
            free(lword);
            return true;
        }
            current = current->next;
        }
        }

    free(lword);
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    int cum = 0;
    // TODO: Improve this hash function
    for (int i = 0; word[i] != '\0'; i++)
    {
        cum += (toupper(word[i]) - 'A') * i;
    }
    return cum % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    for (int i = 0; i < N; i++)
    {
        table[i] = NULL;
    }
    FILE *file = fopen(dictionary, "r");
    char wrd[LENGTH + 1];
    while (fscanf(file, "%s", wrd) != EOF)
    {
        node *new = malloc(sizeof(node));
        new->next = NULL;
        if (new == NULL)
        {
            return false;
        }
        strcpy(new->word, wrd);

        int hashpls = hash(wrd);
        if (table[hashpls] == NULL)
        {
            table[hashpls] = new;
        }
        else
        {
            new->next = table[hashpls];
            table[hashpls] = new;
        }
        wordcount++;
    }
    if (fclose(file) != 0)
    {
        return false;
    }
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return wordcount;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for (int i = 0; i < N; i++)
    {
        node *current = table[i];
        if (table[i] != NULL)
        {
            while (current != NULL)
            {
                node *temp = current;
                current = current->next;
                free(temp);
            }
            table[i] = NULL;
         }
        }
    return true;
}
