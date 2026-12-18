#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define N 15
#define W 8

char grid[N][N], words[W][16] = {
    "COMPUTER", "PROGRAM", "ARRAY", "POINTER",
    "STRING", "FUNCTION", "VARIABLE", "LOOP"
};
int found[W] = {0};

int place(char *word, int dr, int dc) {
    int r, c, i, len = strlen(word), tries;
    for (tries = 0; tries < 3000; tries++) {
        r = rand() % N;
        c = rand() % N;
        for (i = 0; i < len; i++) {
            int x = r + i * dr, y = c + i * dc;
            if (x < 0 || x >= N || y < 0 || y >= N ||
                (grid[x][y] && grid[x][y] != word[i]))
                break;
        }
        if (i == len) {
            for (i = 0; i < len; i++)
                grid[r + i * dr][c + i * dc] = word[i];
            return 1;
        }
    }
    return 0;
}

void makeGrid(void) {
    int i, j, d;
    int dir[8][2] = {{0,1},{1,0},{1,1},{1,-1},
                     {0,-1},{-1,0},{-1,-1},{-1,1}};
    place(words[0], 0, 1);
    place(words[1], 1, 0);
    place(words[2], 1, 1);
    for (i = 3; i < W; i++) {
        d = rand() % 8;
        if (!place(words[i], dir[d][0], dir[d][1]))
            place(words[i], 0, 1);
    }
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            if (!grid[i][j]) grid[i][j] = 'A' + rand() % 26;
}

void showGrid(void) {
    int i, j;
    printf("\n    ");
    for (j = 1; j <= N; j++) printf("%2d ", j);
    printf("\n");
    for (i = 0; i < N; i++) {
        printf("%2d  ", i + 1);
        for (j = 0; j < N; j++) printf(" %c ", grid[i][j]);
        printf("\n");
    }
}

void showWords(void) {
    int i;
    printf("\nWords to find:\n");
    for (i = 0; i < W; i++)
        printf("%s %s\n", words[i], found[i] ? "[FOUND]" : "");
}

int main(void) {
    char guess[40];
    int i, score = 0, count = 0, match;

    srand((unsigned)time(NULL));
    makeGrid();

    printf("WORD SEARCH PUZZLE (15 x 15)\n");
    printf("Find the hidden words. Each correct word = 10 points.\n");
    printf("Type EXIT to finish.\n");
    showGrid();
    showWords();

    while (count < W) {
        printf("\nEnter a word: ");
        if (scanf("%39s", guess) != 1) break;
        for (i = 0; guess[i]; i++) guess[i] = toupper((unsigned char)guess[i]);
        if (strcmp(guess, "EXIT") == 0) break;

        match = -1;
        for (i = 0; i < W; i++)
            if (strcmp(guess, words[i]) == 0) match = i;

        if (match == -1)
            printf("That word is not in the list.\n");
        else if (found[match])
            printf("You already found that word!\n");
        else {
            found[match] = 1;
            count++;
            score += 10;
            printf("Correct! +10 points.\n");
        }
        printf("Current score: %d\n", score);
        showWords();
    }

    printf("\nGAME OVER\nFound: %d/%d words\nFinal score: %d\n", count, W, score);
    if (count == W) printf("Congratulations! You found them all!\n");
    return 0;
}
