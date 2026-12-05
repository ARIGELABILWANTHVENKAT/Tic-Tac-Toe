// Tic Tac Toe - Console Mini Game
// Demonstrates loops, arrays and conditional logic.
// Modes: two players, or player vs computer. Includes a scoreboard and replay.

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

char board[3][3];

// ---------- Input ----------

string readLine(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) {
            cout << "\nInput closed. Exiting.\n";
            exit(0);
        }
        if (!s.empty()) return s;
    }
}

int readNumber(const string &prompt, int lo, int hi) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos;
            int v = stoi(s, &pos);
            if (pos == s.size() && v >= lo && v <= hi) return v;
        } catch (...) {}
        cout << "Please enter a number between " << lo << " and " << hi << ".\n";
    }
}

bool askYesNo(const string &prompt) {
    while (true) {
        string s = readLine(prompt);
        char c = tolower(s[0]);
        if (c == 'y') return true;
        if (c == 'n') return false;
        cout << "Please answer y or n.\n";
    }
}

// ---------- Board logic ----------

void resetBoard() {
    char c = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = c++;
}

void drawBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << "     |     |     \n";
        cout << "  " << board[i][0] << "  |  " << board[i][1] << "  |  " << board[i][2] << "  \n";
        cout << "     |     |     \n";
        if (i < 2) cout << "-----+-----+-----\n";
    }
    cout << "\n";
}

// Position 1-9 maps to row (pos-1)/3 and column (pos-1)%3.
bool isFree(int pos) {
    char c = board[(pos - 1) / 3][(pos - 1) % 3];
    return c != 'X' && c != 'O';
}

void placeMove(int pos, char player) {
    board[(pos - 1) / 3][(pos - 1) % 3] = player;
}

// Returns 'X' or 'O' if that player has three in a row, otherwise ' '.
char checkWinner() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return board[0][i];
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return board[0][2];
    return ' ';
}

bool isDraw() {
    for (int pos = 1; pos <= 9; pos++)
        if (isFree(pos)) return false;
    return true;
}

// ---------- Computer player ----------

// Finds a square where 'player' would win on the next move, or -1.
int findWinningMove(char player) {
    for (int pos = 1; pos <= 9; pos++) {
        if (!isFree(pos)) continue;
        char saved = board[(pos - 1) / 3][(pos - 1) % 3];
        placeMove(pos, player);
        bool wins = (checkWinner() == player);
        board[(pos - 1) / 3][(pos - 1) % 3] = saved;
        if (wins) return pos;
    }
    return -1;
}

int computerMove(char comp, char human) {
    int pos = findWinningMove(comp);       // 1. win if possible
    if (pos != -1) return pos;
    pos = findWinningMove(human);          // 2. block the opponent
    if (pos != -1) return pos;
    if (isFree(5)) return 5;               // 3. take the centre
    int corners[4] = {1, 3, 7, 9};         // 4. then a corner
    for (int i = 0; i < 4; i++)
        if (isFree(corners[i])) return corners[i];
    for (int p = 2; p <= 8; p += 2)        // 5. then any side
        if (isFree(p)) return p;
    return -1;
}

// ---------- Game ----------

// Plays one game. Returns 'X', 'O', or 'D' for a draw.
char playGame(int mode) {
    resetBoard();
    char current = 'X';
    while (true) {
        drawBoard();
        int pos;
        if (mode == 2 && current == 'O') {
            pos = computerMove('O', 'X');
            cout << "Computer chooses position " << pos << ".\n";
        } else {
            while (true) {
                pos = readNumber(string("Player ") + current + ", choose a position (1-9): ", 1, 9);
                if (isFree(pos)) break;
                cout << "That square is already taken. Try again.\n";
            }
        }
        placeMove(pos, current);

        char winner = checkWinner();
        if (winner != ' ') {
            drawBoard();
            return winner;
        }
        if (isDraw()) {
            drawBoard();
            return 'D';
        }
        current = (current == 'X') ? 'O' : 'X';
    }
}

int main() {
    cout << "===== TIC TAC TOE =====\n";
    cout << "1. Two players\n2. Player vs Computer\n";
    int mode = readNumber("Choose mode: ", 1, 2);

    int winsX = 0, winsO = 0, draws = 0;
    string nameO = (mode == 2) ? "Computer (O)" : "Player O";

    do {
        char result = playGame(mode);
        if (result == 'X') {
            winsX++;
            cout << (mode == 2 ? "You win! " : "Player X wins! ") << "Congratulations!\n";
        } else if (result == 'O') {
            winsO++;
            cout << (mode == 2 ? "The computer wins. Better luck next time!\n" : "Player O wins! Congratulations!\n");
        } else {
            draws++;
            cout << "It's a draw!\n";
        }
        cout << "\nScoreboard -> Player X: " << winsX << " | " << nameO << ": " << winsO
             << " | Draws: " << draws << "\n";
    } while (askYesNo("\nPlay again? (y/n): "));

    cout << "Thanks for playing!\n";
    return 0;
}
