#include <iostream>
#include <string>

using namespace std;

// Constants for Game States
const string PLAY = "PLAY";
const string TIE = "TIE";
const string X_WIN = "X_WIN";
const string O_WIN = "O_WIN";

// Constants for Board Logic
const string SPACE_LEFT = "SPACE_LEFT";
const string NO_SPACE = "NO_SPACE";
const string WINNER = "WINNER";

// Function Prototypes
void initializeBoard(char board[3][3]);
void displayBoard(char board[3][3]);
void placeToken(char token, char board[3][3]);
void getLocation(int& row, int& col, char board[3][3]);
string getBoardState(char token, char board[3][3]);
string checkForWinner(char token, char board[3][3]);

int main() {
    char board[3][3];
    char player1 = 'X';
    char player2 = 'O';
    char currentToken = player1;
    string currentState = PLAY;

    initializeBoard(board);
    cout << "Welcome to Tic Tac Toe!" << endl;

    while (currentState == PLAY) {
        displayBoard(board);
        cout << "Player " << (currentToken == player1 ? "1 (X)" : "2 (O)") << "'s turn." << endl;

        placeToken(currentToken, board);
        currentState = getBoardState(currentToken, board);

        if (currentState == PLAY) {
            // Switch players
            currentToken = (currentToken == player1) ? player2 : player1;
        }
    }

    displayBoard(board);

    // Final Result Logic
    if (currentState == X_WIN) cout << "Congratulations! Player 1 (X) Wins!" << endl;
    else if (currentState == O_WIN) cout << "Congratulations! Player 2 (O) Wins!" << endl;
    else if (currentState == TIE) cout << "It's a Tie!" << endl;

    return 0;
}

// 1. Initialize Board
void initializeBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = '*';
        }
    }
}

// 2. Display Board
void displayBoard(char board[3][3]) {
    cout << "\n    1   2   3" << endl; // Column headers
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << " | "; // Row headers
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " | ";
        }
        cout << "\n  -------------" << endl;
    }
}

// 3. Place Token
void placeToken(char token, char board[3][3]) {
    int row, col;
    getLocation(row, col, board);
    board[row][col] = token;
}

// 4. Get Location (with Validation)
void getLocation(int& row, int& col, char board[3][3]) {
    bool valid = false;
    while (!valid) {
        cout << "Enter row (1-3) and column (1-3) separated by a space: ";
        cin >> row >> col;

        // Adjust for 0-based indexing
        int r = row - 1;
        int c = col - 1;

        if (r < 0 || r > 2 || c < 0 || c > 2) {
            cout << "Invalid input! Please stay within rows/cols 1-3." << endl;
        }
        else if (board[r][c] != '*') {
            cout << "That spot is already taken! Try again." << endl;
        }
        else {
            row = r;
            col = c;
            valid = true;
        }
    }
}

// 5. Check for Winner Logic
string checkForWinner(char token, char board[3][3]) {
    // Check Rows and Columns
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == token && board[i][1] == token && board[i][2] == token) ||
            (board[0][i] == token && board[1][i] == token && board[2][i] == token)) {
            return WINNER;
        }
    }

    // Check Diagonals
    if ((board[0][0] == token && board[1][1] == token && board[2][2] == token) ||
        (board[0][2] == token && board[1][1] == token && board[2][0] == token)) {
        return WINNER;
    }

    // Check for available space
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '*') return SPACE_LEFT;
        }
    }

    return NO_SPACE;
}

// 6. Get Board State
string getBoardState(char token, char board[3][3]) {
    string state = checkForWinner(token, board);

    if (state == WINNER) {
        return (token == 'X') ? X_WIN : O_WIN;
    }
    else if (state == NO_SPACE) {
        return TIE;
    }
    return PLAY;
}