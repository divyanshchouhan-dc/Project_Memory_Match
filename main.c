/*
 * MEMORY MATCH - Number Pair Matching Game (console, pure C)
 * Concepts used: 2D arrays, nested loops, if/else, switch,
 *                user-defined functions, rand()/srand().
 * Compile: gcc -Wall main.c -o memory_match
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Biggest grid is Hard (4 x 5), so every array is sized for that */
#define MAX_ROWS 4
#define MAX_COLS 5

/* ANSI colour codes (work in Linux/macOS terminals, Windows Terminal, PowerShell) */
#define RESET  "\033[0m"
#define RED    "\033[1;31m"
#define GREEN  "\033[1;32m"
#define YELLOW "\033[1;33m"
#define CYAN   "\033[1;36m"

/* ---------- Function prototypes ---------- */
void clearScreen(void);
void clearInputBuffer(void);
int  readInteger(int *value);
void waitForEnter(void);
void showMenu(void);
void showInstructions(void);
void chooseDifficulty(int *rows, int *cols);
void setupBoard(int board[][MAX_COLS], int state[][MAX_COLS], int rows, int cols);
void displayBoard(int board[][MAX_COLS], int state[][MAX_COLS], int rows, int cols, int mismatch);
void selectCard(int state[][MAX_COLS], int rows, int cols,
                int *selRow, int *selCol, int firstRow, int firstCol);
int  runGame(int rows, int cols);
void showVictory(int moves, int totalPairs);
int  askPlayAgain(void);
void playGame(void);

/* Clears the terminal using ANSI codes: erase screen + move cursor to top-left */
void clearScreen(void)
{
    printf("\033[2J\033[H");
}

/* Throws away everything left on the current input line (up to and including '\n') */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* keep reading and discarding */
    }
}

/*
 * Safely reads ONE whole number from the keyboard.
 * Returns 1 if the line was a valid integer, 0 otherwise.
 * Typing letters (or "3abc") is rejected and the buffer is cleared,
 * so scanf can never get stuck in an infinite loop.
 */
int readInteger(int *value)
{
    int result;
    int ch;

    result = scanf("%d", value);
    if (result == EOF)          /* input stream closed: quit cleanly */
    {
        exit(0);
    }
    if (result != 1)            /* non-numeric input such as "abc" */
    {
        clearInputBuffer();
        return 0;
    }

    ch = getchar();             /* look at what follows the number */
    while (ch == ' ')           /* ignore trailing spaces */
    {
        ch = getchar();
    }
    if (ch != '\n' && ch != EOF) /* something like "3abc" or "3 4" */
    {
        clearInputBuffer();
        return 0;
    }
    return 1;
}

/* Pauses until the player presses Enter (buffer is already empty here) */
void waitForEnter(void)
{
    printf("\nPress Enter to continue...");
    clearInputBuffer();
}

void showMenu(void)
{
    clearScreen();
    printf(CYAN "==============================\n");
    printf("      MEMORY MATCH GAME\n");
    printf("==============================\n" RESET);
    printf("  1. Play Game\n");
    printf("  2. How to Play (Instructions)\n");
    printf("  3. Exit\n");
    printf(CYAN "------------------------------\n" RESET);
    printf("Enter your choice: ");
}

void showInstructions(void)
{
    clearScreen();
    printf(CYAN "========== HOW TO PLAY ==========\n" RESET);
    printf("1. Cards are hidden and shown as [ * ].\n");
    printf("2. Every number appears exactly twice on the board.\n");
    printf("3. Each turn, pick two cards by typing row and column.\n");
    printf("4. If the two numbers match, they stay open " GREEN "(green)" RESET ".\n");
    printf("5. If they differ " RED "(red)" RESET ", they flip back over.\n");
    printf("6. Match all pairs in as few moves as possible!\n");
    printf("\nStars: 3 = excellent, 2 = good, 1 = keep practising.\n");
    waitForEnter();
}

/* Asks for difficulty with a switch and sets the grid size through pointers */
void chooseDifficulty(int *rows, int *cols)
{
    int choice;
    int valid = 0;

    while (!valid)
    {
        clearScreen();
        printf(CYAN "======= SELECT DIFFICULTY =======\n" RESET);
        printf("  1. Easy   (2 x 2 grid,  2 pairs)\n");
        printf("  2. Medium (4 x 4 grid,  8 pairs)\n");
        printf("  3. Hard   (4 x 5 grid, 10 pairs)\n");
        printf("Enter your choice: ");

        if (!readInteger(&choice))
        {
            printf(RED "Please enter a number (1-3)." RESET);
            waitForEnter();
            continue;
        }

        switch (choice)
        {
            case 1:
                *rows = 2;
                *cols = 2;
                valid = 1;
                break;
            case 2:
                *rows = 4;
                *cols = 4;
                valid = 1;
                break;
            case 3:
                *rows = 4;
                *cols = 5;
                valid = 1;
                break;
            default:
                printf(RED "Invalid choice! Pick 1, 2 or 3." RESET);
                waitForEnter();
                break;
        }
    }
}

/*
 * Fills the board with pairs, shuffles it, and hides every card.
 * Step 1: put pair numbers in order  -> 1 1 2 2 3 3 ...
 * Step 2: Fisher-Yates shuffle to randomise the positions.
 */
void setupBoard(int board[][MAX_COLS], int state[][MAX_COLS], int rows, int cols)
{
    int total = rows * cols;    /* total number of cards */
    int i, j;
    int r1, c1, r2, c2, temp;

    /* Step 1: card number i (counting left-to-right, top-to-bottom) gets value i/2 + 1.
       Integer division makes neighbours share a value: 0,1 -> 1 ; 2,3 -> 2 ; ... */
    for (i = 0; i < total; i++)
    {
        board[i / cols][i % cols] = (i / 2) + 1;
    }

    /* Step 2: Fisher-Yates shuffle. Walk from the last card down to the second card.
       For each position i pick a random position j in [0, i] and swap them.
       i / cols gives the row, i % cols gives the column of a "flattened" index. */
    for (i = total - 1; i > 0; i--)
    {
        j = rand() % (i + 1);

        r1 = i / cols;  c1 = i % cols;
        r2 = j / cols;  c2 = j % cols;

        temp = board[r1][c1];
        board[r1][c1] = board[r2][c2];
        board[r2][c2] = temp;
    }

    /* Step 3: every card starts hidden (state 0) */
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            state[i][j] = 0;
        }
    }
}

/*
 * Prints the grid with row/column numbers.
 * state 0 = hidden  -> [ * ]
 * state 1 = flipped -> yellow (or red if the two flipped cards mismatch)
 * state 2 = matched -> green
 */
void displayBoard(int board[][MAX_COLS], int state[][MAX_COLS], int rows, int cols, int mismatch)
{
    int r, c;

    printf(CYAN "========== MEMORY MATCH ==========\n\n" RESET);

    /* Column numbers across the top */
    printf("    ");
    for (c = 0; c < cols; c++)
    {
        printf(YELLOW "  %d   " RESET, c + 1);
    }
    printf("\n");

    /* One line per row: row number, then each card */
    for (r = 0; r < rows; r++)
    {
        printf(YELLOW " %d  " RESET, r + 1);
        for (c = 0; c < cols; c++)
        {
            if (state[r][c] == 0)
            {
                printf("[ * ] ");
            }
            else if (state[r][c] == 2)
            {
                printf(GREEN "[%2d ]" RESET " ", board[r][c]);
            }
            else if (mismatch)
            {
                printf(RED "[%2d ]" RESET " ", board[r][c]);
            }
            else
            {
                printf(YELLOW "[%2d ]" RESET " ", board[r][c]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

/*
 * Keeps asking until the player gives a valid card.
 * firstRow/firstCol hold the first card of this turn (-1 when picking the first card),
 * so the player cannot choose the same cell twice.
 */
void selectCard(int state[][MAX_COLS], int rows, int cols,
                int *selRow, int *selCol, int firstRow, int firstCol)
{
    int row, col;
    int valid = 0;

    while (!valid)
    {
        printf("Enter row    (1-%d): ", rows);
        if (!readInteger(&row))
        {
            printf(RED "Invalid input! Numbers only.\n" RESET);
            continue;
        }

        printf("Enter column (1-%d): ", cols);
        if (!readInteger(&col))
        {
            printf(RED "Invalid input! Numbers only.\n" RESET);
            continue;
        }

        row--;  /* convert 1-based input to 0-based array index */
        col--;

        if (row < 0 || row >= rows || col < 0 || col >= cols)
        {
            printf(RED "Out of range! Stay inside the grid.\n" RESET);
        }
        else if (state[row][col] == 2)
        {
            printf(RED "That card is already matched!\n" RESET);
        }
        else if (row == firstRow && col == firstCol)
        {
            printf(RED "You already picked that card this turn!\n" RESET);
        }
        else
        {
            valid = 1;
        }
    }

    *selRow = row;
    *selCol = col;
}

/* Plays one full game and returns the number of moves taken */
int runGame(int rows, int cols)
{
    int board[MAX_ROWS][MAX_COLS];   /* hidden numbers */
    int state[MAX_ROWS][MAX_COLS];   /* 0 hidden, 1 revealed, 2 matched */
    int totalPairs = (rows * cols) / 2;
    int matchedPairs = 0;
    int moves = 0;
    int row1, col1, row2, col2;

    setupBoard(board, state, rows, cols);

    while (matchedPairs < totalPairs)
    {
        /* --- pick the first card --- */
        clearScreen();
        displayBoard(board, state, rows, cols, 0);
        printf("Moves: %d   Pairs found: %d/%d\n\n", moves, matchedPairs, totalPairs);
        printf(CYAN "Pick the FIRST card:\n" RESET);
        selectCard(state, rows, cols, &row1, &col1, -1, -1);
        state[row1][col1] = 1;

        /* --- pick the second card --- */
        clearScreen();
        displayBoard(board, state, rows, cols, 0);
        printf("Moves: %d   Pairs found: %d/%d\n\n", moves, matchedPairs, totalPairs);
        printf(CYAN "Pick the SECOND card:\n" RESET);
        selectCard(state, rows, cols, &row2, &col2, row1, col1);
        state[row2][col2] = 1;
        moves++;

        /* --- compare the two cards --- */
        clearScreen();
        if (board[row1][col1] == board[row2][col2])
        {
            state[row1][col1] = 2;   /* lock both cards as matched */
            state[row2][col2] = 2;
            matchedPairs++;
            displayBoard(board, state, rows, cols, 0);
            printf(GREEN "It's a match!\n" RESET);
            waitForEnter();
        }
        else
        {
            displayBoard(board, state, rows, cols, 1);
            printf(RED "No match. Remember those positions!\n" RESET);
            waitForEnter();
            state[row1][col1] = 0;   /* flip both back over */
            state[row2][col2] = 0;
        }
    }

    return moves;
}

/* Victory screen with a star rating based on move efficiency */
void showVictory(int moves, int totalPairs)
{
    int stars;

    if (moves <= (totalPairs * 3) / 2)
    {
        stars = 3;
    }
    else if (moves <= totalPairs * 2)
    {
        stars = 2;
    }
    else
    {
        stars = 1;
    }

    clearScreen();
    printf(GREEN "==============================\n");
    printf("       YOU WIN! CONGRATS!\n");
    printf("==============================\n" RESET);
    printf("Total moves : %d\n", moves);
    printf("Rating      : " YELLOW);
    switch (stars)
    {
        case 3:  printf("* * *  (Excellent!)");     break;
        case 2:  printf("* *    (Good job!)");       break;
        default: printf("*      (Keep practising!)"); break;
    }
    printf(RESET "\n\n");
}

/* Returns 1 to play again, 0 to go back to the main menu */
int askPlayAgain(void)
{
    int choice;

    while (1)
    {
        printf("  1. Play again\n");
        printf("  2. Return to main menu\n");
        printf("Enter your choice: ");
        if (readInteger(&choice))
        {
            if (choice == 1)
            {
                return 1;
            }
            if (choice == 2)
            {
                return 0;
            }
        }
        printf(RED "Invalid choice! Enter 1 or 2.\n" RESET);
    }
}

/* Difficulty -> play -> victory -> replay option */
void playGame(void)
{
    int rows = 0;
    int cols = 0;
    int moves;
    int again = 1;

    while (again)
    {
        chooseDifficulty(&rows, &cols);
        moves = runGame(rows, cols);
        showVictory(moves, (rows * cols) / 2);
        again = askPlayAgain();
    }
}

int main(void)
{
    int choice;
    int running = 1;

    srand((unsigned int)time(NULL));   /* seed once so each run shuffles differently */

    while (running)
    {
        showMenu();
        if (!readInteger(&choice))
        {
            printf(RED "Please enter a number (1-3)." RESET);
            waitForEnter();
            continue;
        }

        switch (choice)
        {
            case 1:
                playGame();
                break;
            case 2:
                showInstructions();
                break;
            case 3:
                printf("Thanks for playing. Goodbye!\n");
                running = 0;
                break;
            default:
                printf(RED "Invalid choice! Pick 1, 2 or 3." RESET);
                waitForEnter();
                break;
        }
    }

    return 0;
}
