#include <iostream>
using namespace std;

#define N 8   // default max size, can be changed

int board[N][N];

// Function to print the board
void printBoard(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == 1)
                cout << "Q ";
            else
                cout << ". ";
        }
        cout << endl;
    }
}

// Function to print queen positions as Q1 -> col
void printQueenPositions(int n) {
    cout << "Queen positions:\n";
    for (int i = 0; i < n; i++) { // row number = queen number
        for (int j = 0; j < n; j++) {
            if (board[i][j] == 1) {
                cout << "Q" << i + 1 << " -> Column " << j + 1 << endl;
            }
        }
    }
    cout << endl;
}

// Check if placing a queen at board[row][col] is safe
bool isSafe(int row, int col, int n) {
    // Check column
    for (int i = 0; i < row; i++)
        if (board[i][col]) return false;

    // Check upper-left diagonal
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j]) return false;

    // Check upper-right diagonal
    for (int i = row, j = col; i >= 0 && j < n; i--, j++)
        if (board[i][j]) return false;

    return true;
}

// Recursive function to solve N-Queens
bool solveNQueens(int row, int n) {
    if (row == n) { // all queens placed
        printBoard(n);
        printQueenPositions(n);
        return true;
    }

    bool foundSolution = false;

    // Try placing queen in each column
    for (int col = 0; col < n; col++) {
        if (isSafe(row, col, n)) {
            board[row][col] = 1;       // place queen
            foundSolution = solveNQueens(row + 1, n) || foundSolution;
            board[row][col] = 0;       // backtrack
        }
    }

    return foundSolution;
}

int main() {
    int n;
    cout << "Enter number of queens (n): ";
    cin >> n;

    if (!solveNQueens(0, n))
        cout << "No solution exists for " << n << " queens." << endl;

    return 0;
}
