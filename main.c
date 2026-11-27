#include <stdio.h>

// Global character array to store the 3x3 Tic Tac Toe board
char board[3][3];

// Global variables to maintain the scores throughout the game
int scoreX = 0;
int scoreO = 0;
int draw = 0;

// Function to create the board
void resetBoard()
{
    int i, j;
    char num = '1';

    // Fill the board with numbers from 1 to 9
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

    // Display all three rows of the board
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

    // Check all three rows for matching symbols
    for ( i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            return 1;
        }
    }

    // Check columns
    // Check all three columns for matching symbols
    for (i = 0; i < 3; i++)
    {
        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
        {
            return 1;
        }
    }

    // Check diagonals
    // Check the diagonal from top-left to bottom-right
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        return 1;
    }

    // Check the diagonal from top-right to bottom-left
    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        return 1;
    }

    // Return 0 if no winning combination is found
    return 0;
}

// Function to check draw
int checkDraw()
{
    int i, j;

    // Check every position on the board
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            // If any position is still empty, the game is not a draw
            if (board[i][j] != 'X' && board[i][j] != 'O')
            {
                return 0;
            }
        }
    }

    // Return 1 if all positions are filled
    return 1;
}

// Function to play the game
void playGame()
{
    int position;
    int row, col;

    // Player X always starts the game
    char player = 'X';

    // Initialize a new empty board
    resetBoard();

    // Continue playing until a winner or draw is declared
    while (1)
    {
        // Display the current board
        displayBoard();

        // Ask the current player to enter a position
        printf("Player %c, enter position (1-9): ", player);

        // Read the player's input and check whether it is a valid integer
        if (scanf("%d", &position) != 1)
        {
            printf("Please enter a valid number!\n");

            // Clear invalid input from the input buffer
            while (getchar() != '\n');
            continue;
        }

        // Check whether the entered position is between 1 and 9
        if (position < 1 || position > 9)
        {
            printf("Please enter a number between 1 and 9!\n");
            continue;
        }

        // Convert the position number into row and column indexes
        // Formula: row = (position - 1) / 3
        //          col = (position - 1) % 3
        row = (position - 1) / 3;
        col = (position - 1) % 3;

        // Check whether the selected position is already occupied
        if (board[row][col] == 'X' || board[row][col] == 'O')
        {
            printf("This position is already taken! Try again.\n");
            continue;
        }

        // Place the current player's symbol in the selected position
        board[row][col] = player;

        // Check whether the current player has won
        if (checkWinner() == 1)
        {
            // Display the final board
            displayBoard();

            printf("Player %c is the winner!\n", player);

            // Increase the score of the winning player
            if (player == 'X')
            {
                scoreX++;
            }
            else
            {
                scoreO++;
            }

            // End the current game
            break;
        }

        // Check whether the game has ended in a draw
        if (checkDraw() == 1)
        {
            // Display the final board
            displayBoard();

            printf("The game is a draw!\n");

            // Increase the draw counter
            draw++;

            // End the current game
            break;
        }

        // Change player
        // Switch the turn between Player X and Player O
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
    // Display the rules and instructions of the game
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
    // Display the total wins and draws recorded so far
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

    // Run the main menu continuously until the user exits
    while (1)
    {
        // Display the main menu options
        printf("\n===== TIC TAC TOE GAME =====\n");
        printf("1. Start Game\n");
        printf("2. Instructions\n");
        printf("3. Scoreboard\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");

        // Read and validate the menu choice
        if (scanf("%d", &choice) != 1)
        {
            printf("Please enter a valid number!\n");

            // Clear invalid input from the input buffer
            while (getchar() != '\n');
            continue;
        }

        // Execute the selected menu option
        switch (choice)
        {
            case 1:

                // Allow the players to play multiple rounds
                do
                {
                    // Start a new game
                    playGame();

                    // Ask whether the players want another round
                    printf("\nDo you want to play again? (y/n): ");
                    scanf(" %c", &again);

                } while (again == 'y' || again == 'Y');

                break;

            case 2:
                // Display game instructions
                instructions();
                break;

            case 3:
                // Display the scoreboard
                showScore();
                break;

            case 4:
                // Exit the program
                printf("\nThank you for playing!\n");
                return 0;

            default:
                // Handle invalid menu choices
                printf("Invalid choice! Please select 1 to 4.\n");
        }
    }

    // Return 0 to indicate successful program execution
    return 0;
}
