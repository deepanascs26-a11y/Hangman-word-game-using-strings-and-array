#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_TRIES 6

int main(void)
{
    /* Array of strings: the word list */
    char words[][20] = {"program", "array", "string", "compiler",
                        "keyboard", "variable", "function", "computer"};
    int total = sizeof(words) / sizeof(words[0]);

    char word[20];          /* the secret word            */
    char display[20];       /* what the player sees       */
    char guessed[27] = "";  /* letters already tried      */
    char line[100];         /* one line of player input   */
    int wrong = 0, i, len;

    srand((unsigned)time(NULL));
    strcpy(word, words[rand() % total]);
    len = strlen(word);

    for (i = 0; i < len; i++)
        display[i] = '_';
    display[len] = '\0';

    printf("=== HANGMAN ===\n");

    while (wrong < MAX_TRIES && strcmp(display, word) != 0)
    {
        printf("\nWord: ");
        for (i = 0; i < len; i++)
            printf("%c ", display[i]);
        printf("\nUsed letters: %s", guessed);
        printf("\nLives left: %d\n", MAX_TRIES - wrong);
        printf("Guess a letter: ");

        if (fgets(line, sizeof(line), stdin) == NULL)
            return 0;

        /* accept exactly one letter */
        if (!isalpha((unsigned char)line[0]) ||
            (line[1] != '\n' && line[1] != '\0'))
        {
            printf("Please enter a single letter.\n");
            continue;
        }

        char ch = tolower((unsigned char)line[0]);

        if (strchr(guessed, ch) != NULL)
        {
            printf("You already tried '%c'.\n", ch);
            continue;
        }

        int n = strlen(guessed);
        guessed[n] = ch;
        guessed[n + 1] = '\0';

        int found = 0;
        for (i = 0; i < len; i++)
        {
            if (word[i] == ch)
            {
                display[i] = ch;
                found = 1;
            }
        }

        if (found)
            printf("Correct!\n");
        else
        {
            wrong++;
            printf("Wrong!\n");
        }
    }

    if (strcmp(display, word) == 0)
        printf("\nYou win! The word was: %s\n", word);
    else
        printf("\nGame over! The word was: %s\n", word);

    return 0;
}
