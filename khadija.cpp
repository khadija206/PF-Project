#include <iostream>
#include <string>
using namespace std;
bool convertSquare(string sq, int &row, int &col) {
    if(sq.length() != 2) {
        return false;
    }
    char letter = sq[0];
    char number = sq[1];
    if (letter >= 'A' && letter <= 'H') {
        letter = letter + 32;
    }
    if (letter < 'a' || letter > 'h') {
        return false;
    }
    if (number < '1' || number > '8') {
        return false;
    }
    col = letter - 'a';
    row = 8 - (number - '0');
    return true;
}

void printSquareName(int row, int col) {
    char letter = 'a' + col;
    char number = '0' + (8 - row);
    cout << letter << number;
}

bool isInputValid(string str1, string str2, int &r1, int &c1, int &r2, int &c2) {
    bool firstOk = convertSquare(str1, r1, c1);
    bool secondOk = convertSquare(str2, r2, c2);
    if (firstOk && secondOk) {
        return true;
    }
    return false;
}

void readMove(char currentPlayer, int &r1, int &c1, int &r2, int &c2) {
    string str1, str2;
    while (true) {
        cout << "Player " << currentPlayer << ", enter move (example: c3 d4): ";
        cin >> str1 >> str2;
        if (isInputValid(str1, str2, r1, c1, r2, c2)) {
            break;
        }
        cout << "Invalid input! Enter squares from a1 to h8." << endl;
    }
}

bool isCurrentPlayersPiece(char board[8][8], int row, int col, char currentPlayer) {
    if (board[row][col] == '.' || board[row][col] == ' ') {
        cout << "Invalid move: That square is empty." << endl;
        return false;
    }
    if (board[row][col] != currentPlayer) {
        cout << "Invalid move: That is not your piece." << endl;
        return false;
    }
    return true;
}

void switchTurn(char &currentPlayer) {
    if (currentPlayer == 'r') {
        currentPlayer = 'w';
    } else {
        currentPlayer = 'r';
    }
}

bool canCapture(char board[8][8], int i, int j, char currentPlayer, int dRow, int dCol) {
    char opp = 'w';
    if (currentPlayer == 'w') {
        opp = 'r';
    }
    int midR = i + dRow;
    int midC = j + dCol;
    int endR = i + (2 * dRow);
    int endC = j + (2 * dCol);
    if (endR < 0 || endR >= 8 || endC < 0 || endC >= 8) {
        return false;
    }
    if (board[midR][midC] == opp && board[endR][endC] == '.') {
        return true;
    }
    return false;
}

bool hasAnyCapture(char board[8][8], char currentPlayer) {
    int dir = -1;
    if (currentPlayer == 'w') {
        dir = 1;
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == currentPlayer) {
                if (canCapture(board, i, j, currentPlayer, dir, -1)) {
                    return true;
                }
                if (canCapture(board, i, j, currentPlayer, dir, 1)) {
                    return true;
                }
            }
        }
    }
    return false;
}

void listAvailableCaptures(char board[8][8], char currentPlayer) {
    int dir = -1;
    if (currentPlayer == 'w') {
        dir = 1;
    }
    cout << "Mandatory capture! Available captures:" << endl;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == currentPlayer) {
                if (canCapture(board, i, j, currentPlayer, dir, -1)) {
                    printSquareName(i, j);
                    cout << " -> ";
                    printSquareName(i + (2 * dir), j - 2);
                    cout << endl;
                }
                if (canCapture(board, i, j, currentPlayer, dir, 1)) {
                    printSquareName(i, j);
                    cout << " -> ";
                    printSquareName(i + (2 * dir), j + 2);
                    cout << endl;
                }
            }
        }
    }
}

int main() {
    char board[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = '.';
        }
    }
    board[5][2] = 'r';
    board[4][3] = 'w';
    char currentPlayer = 'r';
    int r1, c1, r2, c2;
    if (hasAnyCapture(board, currentPlayer)) {
        listAvailableCaptures(board, currentPlayer);
    }
    readMove(currentPlayer, r1, c1, r2, c2);
    if (isCurrentPlayersPiece(board, r1, c1, currentPlayer)) {
        cout << "Valid piece selected! From (" << r1 << "," << c1 << ") to (" << r2 << "," << c2 << ")" << endl;
        switchTurn(currentPlayer);
        cout << "Next turn: " << currentPlayer << endl;
    }
    return 0;
}




#include <iostream>
#include <string>
using namespace std;
bool convertSquare(string sq, int &row, int &col) {
    if (sq.length() != 2) {
        return false;
    }
    char letter = sq[0];
    char number = sq[1];
    if (letter >= 'A' && letter <= 'H') {
        letter = letter + 32;
    }
    if (letter < 'a' || letter > 'h') {
        return false;
    }
    if (number < '1' || number > '8') {
        return false;
    }
    col = letter - 'a';
    row = 8 - (number - '0');
    return true;
}

void printSquareName(int row, int col) {
    char letter = 'a' + col;
    char number = '0' + (8 - row);
    cout << letter << number;
}

bool isInputValid(string str1, string str2, int &r1, int &c1, int &r2, int &c2) {
    bool firstOk = convertSquare(str1, r1, c1);
    bool secondOk = convertSquare(str2, r2, c2);
    if (firstOk && secondOk) {
        return true;
    }
    return false;
}

void readMove(char currentPlayer, int &r1, int &c1, int &r2, int &c2) {
    string str1, str2;
    while (true) {
        cout << "Player " << currentPlayer << ", enter move (example: c3 d4): ";
        cin >> str1 >> str2;
        if (isInputValid(str1, str2, r1, c1, r2, c2)) {
            break;
        }
        cout << "Invalid input! Enter squares from a1 to h8." << endl;
    }
}

bool isCurrentPlayersPiece(char board[8][8], int row, int col, char currentPlayer) {
    if (board[row][col] == '.' || board[row][col] == ' ') {
        cout << "Invalid move: That square is empty." << endl;
        return false;
    }
    if (board[row][col] != currentPlayer) {
        cout << "Invalid move: That is not your piece." << endl;
        return false;
    }
    return true;
}

void switchTurn(char &currentPlayer) {
    if (currentPlayer == 'r') {
        currentPlayer = 'w';
    } else {
        currentPlayer = 'r';
    }
}

bool canCapture(char board[8][8], int i, int j, char currentPlayer, int dRow, int dCol) {
    char opp = 'w';
    if (currentPlayer == 'w') {
        opp = 'r';
    }
    int midR = i + dRow;
    int midC = j + dCol;
    int endR = i + (2 * dRow);
    int endC = j + (2 * dCol);
    if (endR < 0 || endR >= 8 || endC < 0 || endC >= 8) {
        return false;
    }
    if (board[midR][midC] == opp && board[endR][endC] == '.') {
        return true;
    }
    return false;
}

bool hasAnyCapture(char board[8][8], char currentPlayer) {
    int dir = -1;
    if (currentPlayer == 'w') {
        dir = 1;
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == currentPlayer) {
                if (canCapture(board, i, j, currentPlayer, dir, -1)) {
                    return true;
                }
                if (canCapture(board, i, j, currentPlayer, dir, 1)) {
                    return true;
                }
            }
        }
    }
    return false;
}

void listAvailableCaptures(char board[8][8], char currentPlayer) {
    int dir = -1;
    if (currentPlayer == 'w') {
        dir = 1;
    }
    cout << "Mandatory capture! Available captures:" << endl;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == currentPlayer) {
                if (canCapture(board, i, j, currentPlayer, dir, -1)) {
                    printSquareName(i, j);
                    cout << " -> ";
                    printSquareName(i + (2 * dir), j - 2);
                    cout << endl;
                }
                if (canCapture(board, i, j, currentPlayer, dir, 1)) {
                    printSquareName(i, j);
                    cout << " -> ";
                    printSquareName(i + (2 * dir), j + 2);
                    cout << endl;
                }
            }
        }
    }
}

int main() {
    char board[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = '.';
        }
    }
    board[5][2] = 'r';
    board[4][3] = 'w';
    char currentPlayer = 'r';
    int r1, c1, r2, c2;
    if (hasAnyCapture(board, currentPlayer)) {
        listAvailableCaptures(board, currentPlayer);
    }
    readMove(currentPlayer, r1, c1, r2, c2);
    if (isCurrentPlayersPiece(board, r1, c1, currentPlayer)) {
        cout << "Valid piece selected! From (" << r1 << "," << c1 << ") to (" << r2 << "," << c2 << ")" << endl;
        switchTurn(currentPlayer);
        cout << "Next turn: " << currentPlayer << endl;
    }
    return 0;
}

