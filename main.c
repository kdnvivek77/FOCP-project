
#include <stdio.h>

#define SIZE 3

char board[SIZE][SIZE];
int scoreX = 0;
int scoreO = 0;

// Initialize the board
void initializeBoard()
{
    int i, j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            board[i][j] = '-';
        }
    }
}

// Display the board
void displayBoard()
{
    int i, j;

    printf("\n");

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            printf(" %c ", board[i][j]);

            if (j < SIZE - 1)
                printf("|");
        }

        printf("\n");

        if (i < SIZE - 1)
            printf("---+---+---\n");
    }

    printf("\n");
}

// Check whether a player has won
char checkWinner()
{
    int i;

    // Check rows and columns
    for (i = 0; i < SIZE; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2] &&
            board[i][0] != '-')
            return board[i][0];

        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i] &&
            board[0][i] != '-')
            return board[0][i];
    }

    // Check diagonals
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2] &&
        board[0][0] != '-')
        return board[0][0];

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0] &&
        board[0][2] != '-')
        return board[0][2];

    return '\0';
}

// Check whether the board is full
int isBoardFull()
{
    int i, j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == '-')
                return 0;
        }
    }

    return 1;
}

// Accept and validate player moves
void getMove(char player)
{
    int position, row, col;

    while (1)
    {
        printf("Player %c, enter position (1-9): ", player);

        if (scanf("%d", &position) != 1)
        {
            printf("Invalid input! Enter a number.\n");

            while (getchar() != '\n');
            continue;
        }

        if (position < 1 || position > 9)
        {
            printf("Choose a position between 1 and 9.\n");
            continue;
        }

        row = (position - 1) / 3;
        col = (position - 1) % 3;

        if (board[row][col] != '-')
        {
            printf("Position already occupied! Try again.\n");
            continue;
        }

        board[row][col] = player;
        break;
    }
}

// Play one round
void playGame()
{
    char player = 'X';
    char winner;

    initializeBoard();

    while (1)
    {
        displayBoard();

        getMove(player);

        winner = checkWinner();

        if (winner != '\0')
        {
            displayBoard();

            printf("Congratulations! Player %c wins!\n", winner);

            if (winner == 'X')
                scoreX++;
            else
                scoreO++;

            break;
        }

        if (isBoardFull())
        {
            displayBoard();
            printf("The game is a DRAW!\n");
            break;
        }

        // Switch player
        if (player == 'X')
            player = 'O';
        else
            player = 'X';
    }
}

// Main function
int main()
{
    char choice;

    printf("================================\n");
    printf("       TIC-TAC-TOE GAME\n");
    printf("================================\n");

    do
    {
        printf("\nStarting New Game...\n");

        playGame();

        printf("\n========== SCOREBOARD ==========\n");
        printf("Player X: %d\n", scoreX);
        printf("Player O: %d\n", scoreO);
        printf("================================\n");

        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    printf("\nThank you for playing!\n");

    return 0;
}
