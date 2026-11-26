#include <stdio.h>

char board[3][3];

int scoreX = 0;
int scoreO = 0;
int draw = 0;

// Function to create the board
void resetBoard()
{
    int i, j;
    char num = '1';

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            board[i][j] = num;
            num++;
        }
    }
}

// Function to display the board
void displayBoard()
{
    printf("\n");
    printf("       TIC TAC TOE\n\n");

    printf("       %c | %c | %c\n", board[0][0], board[0][1], board[0][2]);
    printf("      ---|---|---\n");
    printf("       %c | %c | %c\n", board[1][0], board[1][1], board[1][2]);
    printf("      ---|---|---\n");
    printf("       %c | %c | %c\n", board[2][0], board[2][1], board[2][2]);

    printf("\n");
}

// Function to check winner
int checkWinner()
{
    int i ;

    for ( i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            return 1;
        }
    }

    // Check columns
    for (i = 0; i < 3; i++)
    {
        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        return 1;
    }

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        return 1;
    }

    return 0;
}

// Function to check draw
int checkDraw()
{
    int i, j;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (board[i][j] != 'X' && board[i][j] != 'O')
            {
                return 0;
            }
        }
    }

    return 1;
}

// Function to play the game
void playGame()
{
    int position;
    int row, col;
    char player = 'X';

    resetBoard();

    while (1)
    {
        displayBoard();

        printf("Player %c, enter position (1-9): ", player);

        if (scanf("%d", &position) != 1)
        {
            printf("Please enter a valid number!\n");

            while (getchar() != '\n');
            continue;
        }

        if (position < 1 || position > 9)
        {
            printf("Please enter a number between 1 and 9!\n");
            continue;
        }

        row = (position - 1) / 3;
        col = (position - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O')
        {
            printf("This position is already taken! Try again.\n");
            continue;
        }

        board[row][col] = player;

        if (checkWinner() == 1)
        {
            displayBoard();

            printf("Player %c is the winner!\n", player);

            if (player == 'X')
            {
                scoreX++;
            }
            else
            {
                scoreO++;
            }

            break;
        }

        if (checkDraw() == 1)
        {
            displayBoard();

            printf("The game is a draw!\n");
            draw++;

            break;
        }

        // Change player
        if (player == 'X')
        {
            player = 'O';
        }
        else
        {
            player = 'X';
        }
    }
}

// Function to show instructions
void instructions()
{
    printf("\n----- GAME INSTRUCTIONS -----\n");
    printf("1. This game has two players.\n");
    printf("2. Player 1 uses X.\n");
    printf("3. Player 2 uses O.\n");
    printf("4. Choose a position from 1 to 9.\n");
    printf("5. Make three same symbols in a row,\n");
    printf("   column or diagonal to win.\n");
    printf("6. If all positions are filled and\n");
    printf("   nobody wins, the game is a draw.\n");
}

// Function to show scores
void showScore()
{
    printf("\n----- SCOREBOARD -----\n");
    printf("Player X Wins: %d\n", scoreX);
    printf("Player O Wins: %d\n", scoreO);
    printf("Draw Games: %d\n", draw);
}

// Main function
int main()
{
    int choice;
    char again;

    while (1)
    {
        printf("\n===== TIC TAC TOE GAME =====\n");
        printf("1. Start Game\n");
        printf("2. Instructions\n");
        printf("3. Scoreboard\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Please enter a valid number!\n");

            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:

                do
                {
                    playGame();

                    printf("\nDo you want to play again? (y/n): ");
                    scanf(" %c", &again);

                } while (again == 'y' || again == 'Y');

                break;

            case 2:
                instructions();
                break;

            case 3:
                showScore();
                break;

            case 4:
                printf("\nThank you for playing!\n");
                return 0;

            default:
                printf("Invalid choice! Please select 1 to 4.\n");
        }
    }

    return 0;
}
