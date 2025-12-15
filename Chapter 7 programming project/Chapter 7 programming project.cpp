#include <iostream>
using namespace std;

const int SIZE = 3;

// boardState values
const int PLAY = 0;
const int TIE = 1;
const int X_WIN = 2;
const int O_WIN = 3;

// checkBoard return values
const int SPACE_LEFT = 10;
const int NO_SPACE = 11;
const int WINNER = 12;

// prototypes
void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(const char board[SIZE][SIZE]);
void placeToken(char token, char board[SIZE][SIZE]);
void getLocation(int& row, int& col, const char board[SIZE][SIZE]);
int getBoardState(char token, const char board[SIZE][SIZE]);
int checkBoard(char token, const char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    char player1_token = 'X';
    char player2_token = 'O';
    int boardState = PLAY;

    initializeBoard(board);
    displayBoard(board);

    while (boardState == PLAY) {
        placeToken(player1_token, board);
        displayBoard(board);
        boardState = getBoardState(player1_token, board);
        if (boardState == X_WIN) break;

        if (boardState == PLAY) {
            placeToken(player2_token, board);
            displayBoard(board);
            boardState = getBoardState(player2_token, board);
        }
    }

    if (boardState == X_WIN) {
        cout << "Player 1 wins" << endl;
    }
    else if (boardState == O_WIN) {
        cout << "Player 2 wins" << endl;
    }
    else {
        cout << "Tie game" << endl;
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = '*';
        }
    }
}

void displayBoard(const char board[SIZE][SIZE]) {
    cout << "  1 2 3\n";
    for (int r = 0; r < SIZE; r++) {
        cout << (r + 1) << " ";
        for (int c = 0; c < SIZE; c++) {
            cout << board[r][c] << " ";
        }
        cout << "\n";
    }
    cout << endl;
}

void placeToken(char token, char board[SIZE][SIZE]) {
    int row, col;

    if (token == 'X')
        cout << "Player 1's turn\n";
    else
        cout << "Player 2's turn\n";

    getLocation(row, col, board);

    // convert (1-3) to (0-2)
    board[row - 1][col - 1] = token;
}

void getLocation(int& row, int& col, const char board[SIZE][SIZE]) {
    while (true) {
        cout << "Enter row number (must be 1, 2, or 3): ";
        cin >> row;
        cout << "Enter column number (must be 1, 2, or 3): ";
        cin >> col;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input.\n";
            continue;
        }

        if (row < 1 || row > 3 || col < 1 || col > 3) {
            cout << "Out of range.\n";
            continue;
        }

        if (board[row - 1][col - 1] != '*') {
            cout << "That spot is taken.\n";
            continue;
        }

        cin.ignore(10000, '\n'); // clear newline
        break;
    }
}

int getBoardState(char token, const char board[SIZE][SIZE]) {
    int state = checkBoard(token, board);

    if (state == WINNER) {
        return (token == 'X') ? X_WIN : O_WIN;
    }

    if (state == NO_SPACE) {
        return TIE;
    }

    return PLAY;
}

int checkBoard(char token, const char board[SIZE][SIZE]) {
    // check rows
    for (int r = 0; r < SIZE; r++) {
        if (board[r][0] == token && board[r][1] == token && board[r][2] == token)
            return WINNER;
    }

    // check columns
    for (int c = 0; c < SIZE; c++) {
        if (board[0][c] == token && board[1][c] == token && board[2][c] == token)
            return WINNER;
    }

    // check diagonals
    if (board[0][0] == token && board[1][1] == token && board[2][2] == token)
        return WINNER;

    if (board[0][2] == token && board[1][1] == token && board[2][0] == token)
        return WINNER;

    // check for any spaces left
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == '*')
                return SPACE_LEFT;
        }
    }

    return NO_SPACE;
}
