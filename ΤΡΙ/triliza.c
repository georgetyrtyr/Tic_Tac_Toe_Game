#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

#define MAX_PLAYERS 100
#define NAME_LEN 50
#define STATS_FILE "stats.txt"

typedef struct {
    char name[NAME_LEN];
    int wins;
    int losses;
    int draws;
} PlayerStats;

char square[10] = { 'o', '1', '2', '3', '4', '5', '6', '7', '8', '9' };

void resetSquare() {
    for (int i = 1; i <= 9; i++) {
        square[i] = '0' + i;
    }
}

void clearInputLine() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int loadStats(PlayerStats list[], int maxCount) {
    FILE *fp = fopen(STATS_FILE, "r");
    if (!fp) return 0;

    int count = 0;
    while (count < maxCount &&
           fscanf(fp, "%49s %d %d %d",
                  list[count].name,
                  &list[count].wins,
                  &list[count].losses,
                  &list[count].draws) == 4) {
        count++;
    }
    fclose(fp);
    return count;
}

void saveStats(PlayerStats list[], int count) {
    FILE *fp = fopen(STATS_FILE, "w");
    if (!fp) {
        printf("Error: could not write to %s\n", STATS_FILE);
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s %d %d %d\n",
                list[i].name,
                list[i].wins,
                list[i].losses,
                list[i].draws);
    }
    fclose(fp);
}

int findOrAddPlayer(PlayerStats list[], int *count, const char *name) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(list[i].name, name) == 0) {
            return i;
        }
    }
    if (*count >= MAX_PLAYERS) return -1;

    int idx = (*count)++;
    strncpy(list[idx].name, name, NAME_LEN - 1);
    list[idx].name[NAME_LEN - 1] = '\0';
    list[idx].wins = 0;
    list[idx].losses = 0;
    list[idx].draws = 0;
    return idx;
}

void recordResult(const char *name, int winDelta, int lossDelta, int drawDelta) {
    PlayerStats list[MAX_PLAYERS];
    int count = loadStats(list, MAX_PLAYERS);
    int idx = findOrAddPlayer(list, &count, name);
    if (idx == -1) return;

    list[idx].wins += winDelta;
    list[idx].losses += lossDelta;
    list[idx].draws += drawDelta;
    saveStats(list, count);
}

void showPlayerStats() {
    char name[NAME_LEN];
    printf("\nEnter player name (no spaces): ");
    if (scanf("%49s", name) != 1) {
        clearInputLine();
        return;
    }
    clearInputLine();

    PlayerStats list[MAX_PLAYERS];
    int count = loadStats(list, MAX_PLAYERS);
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].name, name) == 0) {
            int total = list[i].wins + list[i].losses + list[i].draws;
            printf("\nStatistics for %s\n", list[i].name);
            printf("Games played: %d\n", total);
            printf("Wins:   %d\n", list[i].wins);
            printf("Losses: %d\n", list[i].losses);
            printf("Draws:  %d\n\n", list[i].draws);
            printf("Press any key to return to the menu...\n");
            getch();
            return;
        }
    }
    printf("\nNo statistics found for '%s'.\n\n", name);
    printf("Press any key to return to the menu...\n");
    getch();
}

char menu() {
    char k;
    printf("Tic Tac Toe\n");
    while (1) {
        printf("1.Play against computer\n2.Two players game\n3.See the statistics of a player\n4.Exit\nYour choice: ");
        if (scanf(" %c", &k) != 1) {
            clearInputLine();
            continue;
        }
        clearInputLine();
        if (k == '1' || k == '2' || k == '3' || k == '4') {
            return k;
        }
        printf("Your choice must be between 1 and 4\n");
    }
}

void board() {
    printf("Player 1 (X)  -  Player 2 (O)\n\n\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c \n", square[1], square[2], square[3]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c \n", square[4], square[5], square[6]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c \n", square[7], square[8], square[9]);
    printf("     |     |     \n\n");
}

int checkwin() {
    if (square[1] == square[2] && square[2] == square[3])
        return 1;
    else if (square[4] == square[5] && square[5] == square[6])
        return 1;
    else if (square[7] == square[8] && square[8] == square[9])
        return 1;
    else if (square[1] == square[4] && square[4] == square[7])
        return 1;
    else if (square[2] == square[5] && square[5] == square[8])
        return 1;
    else if (square[3] == square[6] && square[6] == square[9])
        return 1;
    else if (square[1] == square[5] && square[5] == square[9])
        return 1;
    else if (square[3] == square[5] && square[5] == square[7])
        return 1;
    else if (square[1] != '1' && square[2] != '2' && square[3] != '3' &&
             square[4] != '4' && square[5] != '5' && square[6] != '6' &&
             square[7] != '7' && square[8] != '8' && square[9] != '9')
        return 0;
    else
        return -1;
}

char gridChar(int i) {
    switch (i) {
        case -1: return 'X';
        case 0:  return ' ';
        case 1:  return 'O';
    }
    return ' ';
}

void draw(int b[9]) {
    printf(" %c | %c | %c\n", gridChar(b[0]), gridChar(b[1]), gridChar(b[2]));
    printf("---+---+---\n");
    printf(" %c | %c | %c\n", gridChar(b[3]), gridChar(b[4]), gridChar(b[5]));
    printf("---+---+---\n");
    printf(" %c | %c | %c\n", gridChar(b[6]), gridChar(b[7]), gridChar(b[8]));
}

int win(const int b[9]) {
    unsigned wins[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for (int i = 0; i < 8; ++i) {
        if (b[wins[i][0]] != 0 &&
            b[wins[i][0]] == b[wins[i][1]] &&
            b[wins[i][0]] == b[wins[i][2]])
            return b[wins[i][2]];
    }
    return 0;
}

int minimax(int b[9], int player) {
    int winner = win(b);
    if (winner != 0) return winner * player;

    int move = -1;
    int score = -2;
    for (int i = 0; i < 9; ++i) {
        if (b[i] == 0) {
            b[i] = player;
            int thisScore = -minimax(b, player * -1);
            if (thisScore > score) {
                score = thisScore;
                move = i;
            }
            b[i] = 0;
        }
    }
    if (move == -1) return 0;
    return score;
}

void computerMove(int b[9]) {
    int move = -1;
    int score = -2;
    for (int i = 0; i < 9; ++i) {
        if (b[i] == 0) {
            b[i] = 1;
            int tempScore = -minimax(b, -1);
            b[i] = 0;
            if (tempScore > score) {
                score = tempScore;
                move = i;
            }
        }
    }
    b[move] = 1;
}

void playerMove(int b[9]) {
    int move = 0;
    do {
        printf("\nInput move ([0..8]): ");
        scanf("%d", &move);
        clearInputLine();
        printf("\n");
    } while (move >= 9 || move < 0 || b[move] != 0);
    b[move] = -1;
}

int main() {
    while (1) {
        char k = menu();
        if (k == '2') {
            char p1Name[NAME_LEN], p2Name[NAME_LEN];
            printf("Player 1 name (no spaces): ");
            scanf("%49s", p1Name);
            clearInputLine();
            printf("Player 2 name (no spaces): ");
            scanf("%49s", p2Name);
            clearInputLine();

            resetSquare();
            int player1 = 1, i, choice;
            char mark;
            do {
                board();
                player1 = (player1 % 2) ? 1 : 2;
                printf("Player %d, enter a number:  ", player1);
                if (scanf("%d", &choice) != 1) {
                    choice = -1;
                }
                clearInputLine();
                mark = (player1 == 1) ? 'X' : 'O';
                if (choice >= 1 && choice <= 9 && square[choice] == '0' + choice) {
                    square[choice] = mark;
                } else {
                    printf("Invalid move\n");
                    player1--;
                }
                i = checkwin();
                player1++;
            } while (i == -1);

            board();
            if (i == 1) {
                int winner = --player1;
                printf("==>\aPlayer %d wins\n\n", winner);
                if (winner == 1) {
                    recordResult(p1Name, 1, 0, 0);
                    recordResult(p2Name, 0, 1, 0);
                } else {
                    recordResult(p2Name, 1, 0, 0);
                    recordResult(p1Name, 0, 1, 0);
                }
            } else {
                printf("==>\aGame draw\n\n");
                recordResult(p1Name, 0, 0, 1);
                recordResult(p2Name, 0, 0, 1);
            }
            getch();
        } else if (k == '1') {
            char pName[NAME_LEN];
            int player = 0;
            printf("Enter your name (no spaces): ");
            scanf("%49s", pName);
            clearInputLine();

            int b[9] = {0,0,0,0,0,0,0,0,0};
            printf("Computer: O, You: X\nPlay (1)st or (2)nd? ");
            scanf("%d", &player);
            clearInputLine();
            printf("\n");

            for (unsigned turn = 0; turn < 9 && win(b) == 0; ++turn) {
                if ((turn + player) % 2 == 0)
                    computerMove(b);
                else {
                    draw(b);
                    playerMove(b);
                }
            }
            switch (win(b)) {
                case 0:
                    printf("A draw. How droll.\n\n");
                    recordResult(pName, 0, 0, 1);
                    break;
                case 1:
                    draw(b);
                    printf("You lose.\n\n");
                    recordResult(pName, 0, 1, 0);
                    break;
                case -1:
                    printf("You win. Inconceivable!\n\n");
                    recordResult(pName, 1, 0, 0);
                    break;
            }
        } else if (k == '3') {
            showPlayerStats();
            } else if (k == '4') {
                exit(0);
                }
    }
}

