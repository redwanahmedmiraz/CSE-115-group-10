
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define SIZE 15
#define MAX_WORDS 10
#define MAX_LENGTH 15

char grid[SIZE][SIZE];
char words[MAX_WORDS][MAX_LENGTH];

int wordCount;

// Possible movement directions
int rowDir[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int colDir[] = {-1, 0, 1, -1, 1, -1, 0, 1};

// Initialize the grid
void initializeGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

// Check whether a word can fit in a direction
int canPlaceWord(char word[], int row, int col,
                 int direction) {

    int len = strlen(word);

    int endRow = row + (len - 1) * rowDir[direction];
    int endCol = col + (len - 1) * colDir[direction];

    if (endRow < 0 || endRow >= SIZE ||
        endCol < 0 || endCol >= SIZE) {
        return 0;
    }

    for (int i = 0; i < len; i++) {

        int r = row + i * rowDir[direction];
        int c = col + i * colDir[direction];

        if (grid[r][c] != '.' && grid[r][c] != word[i]) {
            return 0;
        }
    }

    return 1;
}

// Place a word randomly in the grid
int placeWord(char word[]) {

    int len = strlen(word);

    if (len > SIZE) {
        return 0;
    }

    for (int attempt = 0; attempt < 1000; attempt++) {

        int row = rand() % SIZE;
        int col = rand() % SIZE;
        int direction = rand() % 8;

        if (canPlaceWord(word, row, col, direction)) {

            for (int i = 0; i < len; i++) {

                int r = row + i * rowDir[direction];
                int c = col + i * colDir[direction];

                grid[r][c] = word[i];
            }

            return 1;
        }
    }

    return 0;
}

// Fill empty spaces with random letters
void fillGrid() {

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {

            if (grid[i][j] == '.') {
                grid[i][j] = 'A' + rand() % 26;
            }
        }
    }
}

// Display the generated puzzle
void displayGrid() {

    printf("\n========== WORD SEARCH PUZZLE ==========\n\n");

    printf("   ");

    for (int j = 0; j < SIZE; j++) {
        printf("%2d ", j + 1);
    }

    printf("\n");

    for (int i = 0; i < SIZE; i++) {

        printf("%2d ", i + 1);

        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", grid[i][j]);
        }

        printf("\n");
    }
}

// Display the list of hidden words
void displayWords() {

    printf("\n========== WORDS TO FIND ==========\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%d. %s\n", i + 1, words[i]);
    }
}

// Take words from the user
void inputWords() {

    printf("How many words do you want to enter? (1-%d): ",
           MAX_WORDS);

    scanf("%d", &wordCount);

    while (wordCount < 1 || wordCount > MAX_WORDS) {
        printf("Invalid number! Enter between 1 and %d: ",
               MAX_WORDS);
        scanf("%d", &wordCount);
    }

    for (int i = 0; i < wordCount; i++) {

        int valid;

        do {
            valid = 1;

            printf("Enter word %d (maximum %d letters): ",
                   i + 1, MAX_LENGTH);

            scanf("%19s", words[i]);

            for (int j = 0; words[i][j] != '\0'; j++) {
                words[i][j] = toupper((unsigned char)words[i][j]);

                if (!isalpha((unsigned char)words[i][j])) {
                    valid = 0;
                }
            }

            if (strlen(words[i]) > SIZE) {
                valid = 0;
            }

            if (!valid) {
                printf("Invalid word! Use letters only, "
                       "maximum %d characters.\n", SIZE);
            }

        } while (!valid);
    }
}

// Main function
int main() {

    int success;

    srand(time(NULL));

    printf("\n");
    printf("====================================\n");
    printf("       WORD SEARCH GENERATOR\n");
    printf("====================================\n");

    printf("\nWelcome to Word Search Generator!\n\n");

    inputWords();

    initializeGrid();

    printf("\nGenerating your puzzle...\n");

    for (int i = 0; i < wordCount; i++) {

        success = placeWord(words[i]);

        if (!success) {
            printf("Could not place word: %s\n", words[i]);
            printf("Please try again with fewer or shorter words.\n");
            return 1;
        }
    }

    fillGrid();

    displayGrid();

    displayWords();

    printf("\n====================================\n");
    printf("       PUZZLE GENERATED!\n");
    printf("====================================\n");

    return 0;
}

