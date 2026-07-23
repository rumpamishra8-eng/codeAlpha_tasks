#include <iostream>
using namespace std;

const int SIZE = 9;

// Function to check whether placing a number is valid
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num)
{
    // Check the row
    for (int x = 0; x < SIZE; x++)
    {
        if (grid[row][x] == num)
            return false;
    }

    // Check the column
    for (int x = 0; x < SIZE; x++)
    {
        if (grid[x][col] == num)
            return false;
    }

    // Check the 3x3 subgrid
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (grid[startRow + i][startCol + j] == num)
                return false;
        }
    }

    return true;
}

// Function to solve Sudoku using Backtracking
bool solveSudoku(int grid[SIZE][SIZE])
{
    int row = -1, col = -1;
    bool emptyCellFound = false;

    // Find the first empty cell
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (grid[i][j] == 0)
            {
                row = i;
                col = j;
                emptyCellFound = true;
                break;
            }
        }

        if (emptyCellFound)
            break;
    }

    // If no empty cell is found, Sudoku is solved
    if (!emptyCellFound)
        return true;

    // Try placing numbers 1 to 9
    for (int num = 1; num <= 9; num++)
    {
        if (isSafe(grid, row, col, num))
        {
            grid[row][col] = num;

            if (solveSudoku(grid))
                return true;

            // Backtrack
            grid[row][col] = 0;
        }
    }

    return false;
}

// Function to print the Sudoku grid
void printGrid(int grid[SIZE][SIZE])
{
    cout << "\nSolved Sudoku:\n\n";

    for (int i = 0; i < SIZE; i++)
    {
        if (i % 3 == 0 && i != 0)
            cout << "-------------------------\n";

        for (int j = 0; j < SIZE; j++)
        {
            if (j % 3 == 0 && j != 0)
                cout << "| ";

            cout << grid[i][j] << " ";
        }

        cout << endl;
    }
}

// Main Function
int main()
{
    int grid[SIZE][SIZE] =
    {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };

    cout << "Sudoku Solver using Backtracking Algorithm\n";

    if (solveSudoku(grid))
    {
        printGrid(grid);
    }
    else
    {
        cout << "\nNo solution exists for the given Sudoku puzzle.\n";
    }

    return 0;
}