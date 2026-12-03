#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

void showMenu(void);
void showInstructions(void);
void printHangman(int wrong);
void setupWord(char secret[], char display[]);
int checkLetter(char secret[], char *display, char guess);
int checkWin(char display[]);
void startGame(void);

int main(void) {
    int choice;

    srand((unsigned int)time(NULL));

    while (1) {
        showMenu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("\nInvalid input! Please enter a number (1-3).\n");
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                startGame();
                break;
            case 2:
                showInstructions();
                break;
            case 3:
                printf("\nThank you for playing Hangman! Bye!\n");
                return 0;
            default:
                printf("\nWrong choice! Please choose 1, 2, or 3.\n");
        }
    }
}

void showMenu(void) {
    printf("\n====================================\n");
    printf("        HANGMAN GAME IN C           \n");
    printf("====================================\n");
    printf("1. Start New Game\n");
    printf("2. How to Play\n");
    printf("3. Exit\n");
    printf("------------------------------------\n");
}

void showInstructions(void) {
    printf("\n--- HOW TO PLAY ---\n");
    printf("1. Computer will pick a random word.\n");
    printf("2. You have to guess the word one letter at a time.\n");
    printf("3. You get 6 wrong chances.\n");
    printf("4. Guess the full word before 6 wrong attempts to win!\n");
}

void printHangman(int wrong) {
    printf("\n  +---+\n");
    printf("  |   |\n");

    if (wrong >= 1)
        printf("  |   O\n");
    else
        printf("  |    \n");

    if (wrong == 2)
        printf("  |   |\n");
    else if (wrong == 3)
        printf("  |  /|\n");
    else if (wrong >= 4)
        printf("  |  /|\\\n");
    else
        printf("  |    \n");

    if (wrong == 5)
        printf("  |  / \n");
    else if (wrong >= 6)
        printf("  |  / \\\n");
    else
        printf("  |    \n");

    printf("  |\n");
    printf("=========\n");
}

void setupWord(char secret[], char display[]) {
    int i;
    int len = (int)strlen(secret);

    for (i = 0; i < len; i++) {
        display[i] = '_';
    }
    display[len] = '\0';
}

int checkLetter(char secret[], char *display, char guess) {
    int i, found = 0;
    int len = (int)strlen(secret);

    for (i = 0; i < len; i++) {
        if (secret[i] == guess) {
            *(display + i) = guess;
            found = 1;
        }
    }
    return found;
}

int checkWin(char display[]) {
    int i;
    int len = (int)strlen(display);

    for (i = 0; i < len; i++) {
        if (display[i] == '_') {
            return 0;
        }
    }
    return 1;
}

void startGame(void) {
    char wordList[12][20] = {
        "COMPUTER", "PROGRAM", "POINTER", "FUNCTION",
        "VARIABLE", "COMPILER", "KEYBOARD", "MONITOR",
        "NETWORK", "STORAGE", "BOOLEAN", "INTEGER"
    };

    char secretWord[20];
    char displayWord[20];
    char guessedLetters[26];
    int guessedCount;
    int wrongTries;
    int maxTries = 6;
    char guess;
    char playAgain = 'Y';
    int i, alreadyGuessed;

    while (playAgain == 'Y' || playAgain == 'y') {
        int randomIndex = rand() % 12;
        strcpy(secretWord, wordList[randomIndex]);

        setupWord(secretWord, displayWord);
        guessedCount = 0;
        wrongTries = 0;

        printf("\n--- GAME STARTED! ---\n");

        while (wrongTries < maxTries && checkWin(displayWord) == 0) {
            printHangman(wrongTries);

            printf("Word: ");
            for (i = 0; displayWord[i] != '\0'; i++) {
                printf("%c ", displayWord[i]);
            }

            printf("\nChances left: %d", maxTries - wrongTries);

            printf("\nGuessed letters: ");
            if (guessedCount == 0) {
                printf("None");
            } else {
                for (i = 0; i < guessedCount; i++) {
                    printf("%c ", guessedLetters[i]);
                }
            }

            printf("\n\nEnter a letter: ");
            if (scanf(" %c", &guess) != 1) {
                while (getchar() != '\n');
                printf("Invalid input! Please enter an alphabet (A-Z).\n");
                continue;
            }
            while (getchar() != '\n');

            if (!isalpha((unsigned char)guess)) {
                printf("Invalid input! Please enter an alphabet (A-Z).\n");
                continue;
            }

            guess = (char)toupper((unsigned char)guess);

            alreadyGuessed = 0;
            for (i = 0; i < guessedCount; i++) {
                if (guessedLetters[i] == guess) {
                    alreadyGuessed = 1;
                    break;
                }
            }

            if (alreadyGuessed == 1) {
                printf("You already guessed '%c'! Try another letter.\n", guess);
                continue;
            }

            guessedLetters[guessedCount] = guess;
            guessedCount++;

            if (checkLetter(secretWord, displayWord, guess) == 1) {
                printf("Good job! '%c' is in the word.\n", guess);
            } else {
                wrongTries++;
                printf("Oops! '%c' is NOT in the word.\n", guess);
            }
        }

        printHangman(wrongTries);

        if (checkWin(displayWord) == 1) {
            printf("\nCONGRATULATIONS! You guessed the word: %s\n", secretWord);
        } else {
            printf("\nGAME OVER! You ran out of chances.\n");
            printf("The correct word was: %s\n", secretWord);
        }

        printf("\nDo you want to play again? (Y/N): ");
        if (scanf(" %c", &playAgain) != 1) {
            playAgain = 'N';
        }
        while (getchar() != '\n');
    }
} 
