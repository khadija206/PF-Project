#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <cstdlib>
using namespace std;
const int Size = 8;
bool darksquare(int row, int col) {
    return (row + col) % 2 == 1;
}
void initilizeboard(char board[8][8]) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (darksquare(row, col)) board[row][col] = '.';
            else board[row][col] = ' ';
        }
    }
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 8; col++) {
            if (darksquare(row, col)) board[row][col] = 'w';
        }
    }
    for (int row = 5; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (darksquare(row, col)) board[row][col] = 'r';
        }
    }
}

void printboard(char board[8][8]) {
    int redcount = 0, whitecount = 0;
    cout << "   a  b  c  d  e  f  g  h " << endl;
    for (int row = 0; row<8; row++) {
        cout <<" "<< 8 - row << " ";
        for (int col = 0; col < 8; col++) {
            char piece = board[row][col];
            if (piece == 'r' || piece == 'R') redcount++;
            else if (piece == 'w' || piece == 'W') whitecount++;
            cout << " " << piece << " ";
        }
        cout << " " << 8 - row << endl;
    }
    cout << endl << "RED pieces=" << redcount << endl;
    cout << "WHITE pieces=" << whitecount << endl;
}
int countPieces(char board[8][8], char player) {
    int count = 0;
    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            if(player == 'r' && (board[i][j] == 'r' || board[i][j] == 'R')) {
                count++;
            }
            else if(player == 'w' && (board[i][j] == 'w' || board[i][j] == 'W')) {
                count++;
            }
        }
    }

    return count;
}

void displayPieceStatus(char board[8][8]) {
    int redRemaining = countPieces(board, 'r');
    int whiteRemaining = countPieces(board, 'w');
    int redCaptured = 12 - redRemaining;
    int whiteCaptured = 12 - whiteRemaining;
    cout << "\n----- PIECE STATUS -----" << endl;
    cout << "Red Player:" << endl;
    cout << "Pieces Remaining: " << redRemaining << endl;
    cout << "Pieces Captured: " << whiteCaptured << endl;
    cout << "\nWhite Player:" << endl;
    cout << "Pieces Remaining: " << whiteRemaining << endl;
    cout << "Pieces Captured: " << redCaptured << endl;
    cout << "------------------------" << endl;
}
bool validmove(char board[8][8], int from_row, int from_col,
               int to_row, int to_col, char current_player) {
    if (from_row < 0 || from_row >= 8 || from_col < 0 || from_col >= 8 ||
        to_row < 0 || to_row >= 8 || to_col < 0 || to_col >= 8) return false;

    char piece = board[from_row][from_col];
    if (current_player == 'r' && piece != 'r' && piece != 'R') return false;
    if (current_player == 'w' && piece != 'w' && piece != 'W') return false;
    if (board[to_row][to_col] != '.' || !darksquare(to_row, to_col)) return false;

    int row_difference = to_row - from_row;
    int col_difference = to_col - from_col;
    if (abs(col_difference) != 1) return false;

    if (piece == 'R' || piece == 'W') {
        return abs(row_difference) == 1;
    }
    if (current_player == 'r' && row_difference == -1) return true;
    if (current_player == 'w' && row_difference == 1) return true;
    return false;
}

void piecemove(char board[8][8], int from_row, int from_col,
               int to_row, int to_col) {
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = '.';
}

bool validcapture(char board[8][8], int from_row, int from_col,
                  int to_row, int to_col, char current_player) {
    if (from_row < 0 || from_row >= 8 || from_col < 0 || from_col >= 8 ||
        to_row < 0 || to_row >= 8 || to_col < 0 || to_col >= 8) return false;

    char piece = board[from_row][from_col];
    if (current_player == 'r' && piece != 'r' && piece != 'R') return false;
    if (current_player == 'w' && piece != 'w' && piece != 'W') return false;

    int row_difference = to_row - from_row;
    int col_difference = to_col - from_col;
    if (abs(row_difference) != 2 || abs(col_difference) != 2) return false;

    if (piece == 'r' && row_difference != -2) return false;
    if (piece == 'w' && row_difference != 2) return false;

    int midrow = (from_row + to_row) / 2;
    int midcol = (from_col + to_col) / 2;
    char opponent1 = (current_player == 'r') ? 'w' : 'r';
    char opponent2 = (current_player == 'r') ? 'W' : 'R';

    if (board[midrow][midcol] != opponent1 && board[midrow][midcol] != opponent2)
        return false;
    if (board[to_row][to_col] != '.') return false;
    return true;
}
void showLegalMoves(char board[8][8],int row, int col,char currentPlayer)
{
    char tempBoard[8][8];
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            tempBoard[i][j]=board[i][j];
        }
    }
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (validmove(board, row, col, i, j, currentPlayer) ||
                validcapture(board, row, col, i, j, currentPlayer))
            {
                tempBoard[i][j] = '*';
            }
        }
    }
    cout << "\n* represents a legal destination\n";
    printboard(tempBoard);
}
void makecapture(char board[8][8], int from_row, int from_col,
                 int to_row, int to_col) {
    int midrow = (from_row + to_row) / 2;
    int midcol = (from_col + to_col) / 2;
    board[midrow][midcol] = '.';
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = '.';
}

void makeKing(char board[8][8], int row, int col) {
    if (board[row][col] == 'r' && row == 0) board[row][col] = 'R';
    else if (board[row][col] == 'w' && row == 7) board[row][col] = 'W';
}

bool againCapture(char board[8][8], int row, int col, char current_player) {
    if (validcapture(board, row, col, row - 2, col - 2, current_player)) return true;
    if (validcapture(board, row, col, row - 2, col + 2, current_player)) return true;
    if (validcapture(board, row, col, row + 2, col - 2, current_player)) return true;
    if (validcapture(board, row, col, row + 2, col + 2, current_player)) return true;
    return false;
}

bool hasPieces(char board[8][8], char player) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (player == 'r' && (board[row][col] == 'r' || board[row][col] == 'R'))
                return true;
            if (player == 'w' && (board[row][col] == 'w' || board[row][col] == 'W'))
                return true;
        }
    }
    return false;
}

bool hasAnyLegalMove(char board[8][8], char player) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            for (int new_row = 0; new_row < 8; new_row++) {
                for (int new_col = 0; new_col < 8; new_col++) {
                    if (validmove(board, row, col, new_row, new_col, player) ||
                        validcapture(board, row, col, new_row, new_col, player))
                        return true;
                }
            }
        }
    }
    return false;
}

char checkWinner(char board[8][8]) {
    if (!hasPieces(board, 'r') || !hasAnyLegalMove(board, 'r')) return 'w';
    if (!hasPieces(board, 'w') || !hasAnyLegalMove(board, 'w')) return 'r';
    return ' ';
}

bool hasAnyCapture(char board[8][8], char player) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (againCapture(board, row, col, player)) {
                cout << "Capture available from row " << row
                     << ", column " << col << endl;
                return true;
            }
        }
    }
    return false;
}

bool convertSquare(string sq, int &row, int &col) {
    if (sq.length() != 2) return false;
    char letter = sq[0];
    char number = sq[1];
    if (letter >= 'A' && letter <= 'H') letter = letter + 32;
    if (letter < 'a' || letter > 'h' || number < '1' || number > '8')
        return false;
    col = letter - 'a';
    row = 8 - (number - '0');
    return true;
}
bool readSquare(string message, int &row, int &col)
{
    string square;
    cout << message;
    cin >> square;
    return convertSquare(square, row, col);
}
void printSquareName(int row, int col) {
    char letter = 'a' + col;
    char number = '0' + (8 - row);
    cout << letter << number;
}

bool isInputValid(string str1, string str2, int &r1, int &c1, int &r2, int &c2) {
    return convertSquare(str1, r1, c1) && convertSquare(str2, r2, c2);
}

void readMove(char currentPlayer, int &r1, int &c1, int &r2, int &c2) {
    string str1, str2;
    while (true) {
        cout << "Player " << currentPlayer << ", enter move (example: c3 d4): ";
        cin >> str1 >> str2;
        if (isInputValid(str1, str2, r1, c1, r2, c2)) break;
        cout << "Invalid input! Enter squares from a1 to h8." << endl;
    }
}

bool isCurrentPlayersPiece(char board[8][8], int row, int col, char currentPlayer) {
    if (row < 0 || row >= 8 || col < 0 || col >= 8) return false;
    if (currentPlayer == 'r') return board[row][col] == 'r' || board[row][col] == 'R';
    if (currentPlayer == 'w') return board[row][col] == 'w' || board[row][col] == 'W';
    return false;
}

void switchTurn(char &currentPlayer) {
    if (currentPlayer == 'r') currentPlayer = 'w';
    else currentPlayer = 'r';
}

bool canCapture(char board[8][8], int i, int j, char currentPlayer,
                int dRow, int dCol) {
    int midR = i + dRow;
    int midC = j + dCol;
    int endR = i + (2 * dRow);
    int endC = j + (2 * dCol);
    if (midR < 0 || midR >= 8 || midC < 0 || midC >= 8 ||
        endR < 0 || endR >= 8 || endC < 0 || endC >= 8) return false;

    char opp1 = (currentPlayer == 'r') ? 'w' : 'r';
    char opp2 = (currentPlayer == 'r') ? 'W' : 'R';
    return isCurrentPlayersPiece(board, i, j, currentPlayer) &&
           (board[midR][midC] == opp1 || board[midR][midC] == opp2) &&
           board[endR][endC] == '.';
}

void listAvailableCaptures(char board[8][8], char currentPlayer) {
    cout << "Mandatory capture! Available captures:" << endl;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int dr = -1; dr <= 1; dr += 2) {
                for (int dc = -1; dc <= 1; dc += 2) {
                    if (canCapture(board, i, j, currentPlayer, dr, dc)) {
                        printSquareName(i, j);
                        cout << " -> ";
                        printSquareName(i + 2 * dr, j + 2 * dc);
                        cout << endl;
                    }
                }
            }
        }
    }
}

bool saveGame(char board[8][8], char currentPlayer) {
    ofstream fout("checkers.txt");
    if (!fout) {
        cout << "File could not be opened!" << endl;
        return false;
    }
    fout << currentPlayer << endl;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            char piece = board[i][j];
            if (piece == ' ') piece = '#';
            fout << piece;
        }
        fout << endl;
    }
    fout.close();
    cout << "Game saved successfully!" << endl;
    return true;
}

bool loadGame(char board[8][8], char &currentPlayer) {
    ifstream fin("checkers.txt");
    if (!fin) {
        cout << "No saved game found!" << endl;
        return false;
    }

    char tempBoard[8][8];
    char tempPlayer;
    if (!(fin >> tempPlayer) || (tempPlayer != 'r' && tempPlayer != 'w')) {
        cout << "Invalid save file!" << endl;
        return false;
    }

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (!(fin >> tempBoard[i][j])) {
                cout << "File is incomplete!" << endl;
                return false;
            }
            if (tempBoard[i][j] == '#') tempBoard[i][j] = ' ';
            else if (tempBoard[i][j] != '.' && tempBoard[i][j] != 'r' &&
                     tempBoard[i][j] != 'w' && tempBoard[i][j] != 'R' &&
                     tempBoard[i][j] != 'W') {
                cout << "Invalid board data!" << endl;
                return false;
            }
        }
    }

    char extra;
    if (fin >> extra) {
        cout << "Invalid save file!" << endl;
        return false;
    }

    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            board[i][j] = tempBoard[i][j];

    currentPlayer = tempPlayer;
    fin.close();
    cout << "Game loaded successfully!" << endl;
    return true;
}

bool hasFurtherCapture(char board[8][8], int row, int col, char currentPlayer) {
    return againCapture(board, row, col, currentPlayer);
}

bool computerMove(char board[8][8], char currentPlayer) {
    int fromRow = -1, fromCol = -1, toRow = -1, toCol = -1;

    for (int i = 0; i < 8 && fromRow == -1; i++) {
        for (int j = 0; j < 8 && fromRow == -1; j++) {
            for (int dr = -2; dr <= 2; dr += 4) {
                for (int dc = -2; dc <= 2; dc += 4) {
                    if (validcapture(board, i, j, i + dr, j + dc, currentPlayer)) {
                        fromRow = i;
                        fromCol = j;
                        toRow = i + dr;
                        toCol = j + dc;
                        break;
                    }
                }
                if (fromRow != -1) break;
            }
        }
    }

    if (fromRow != -1) {
        char oldPiece = board[fromRow][fromCol];
        makecapture(board, fromRow, fromCol, toRow, toCol);
        makeKing(board, toRow, toCol);
        cout << "Computer made a capture!" << endl;

        bool promoted = (oldPiece == 'r' && board[toRow][toCol] == 'R') ||
                        (oldPiece == 'w' && board[toRow][toCol] == 'W');

        while (!promoted && hasFurtherCapture(board, toRow, toCol, currentPlayer)) {
            bool nextFound = false;
            for (int dr = -2; dr <= 2 && !nextFound; dr += 4) {
                for (int dc = -2; dc <= 2; dc += 4) {
                    int newRow = toRow + dr;
                    int newCol = toCol + dc;
                    if (validcapture(board, toRow, toCol, newRow, newCol, currentPlayer)) {
                        char before = board[toRow][toCol];
                        makecapture(board, toRow, toCol, newRow, newCol);
                        toRow = newRow;
                        toCol = newCol;
                        makeKing(board, toRow, toCol);
                        if ((before == 'r' && board[toRow][toCol] == 'R') ||
                            (before == 'w' && board[toRow][toCol] == 'W'))
                            promoted = true;
                        nextFound = true;
                        break;
                    }
                }
            }
            if (!nextFound || promoted) break;
        }
        return true;
    }

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int dr = -1; dr <= 1; dr += 2) {
                for (int dc = -1; dc <= 1; dc += 2) {
                    if (validmove(board, i, j, i + dr, j + dc, currentPlayer)) {
                        piecemove(board, i, j, i + dr, j + dc);
                        makeKing(board, i + dr, j + dc);
                        cout << "Computer made a move!" << endl;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool hasLegalMove(char board[8][8], char currentPlayer) {
    return hasAnyLegalMove(board, currentPlayer);
}

void playGame(char board[8][8], char &currentPlayer, bool vsComputer) {
    int r1, c1, r2, c2;
    char saveChoice;
    while (true) {
        printboard(board);
        displayPieceStatus(board);
        if (!hasPieces(board, currentPlayer) || !hasLegalMove(board, currentPlayer)) {
            if (currentPlayer == 'r') cout << "White wins!" << endl;
            else cout << "Red wins!" << endl;
            break;
        }

        if (vsComputer && currentPlayer == 'w') {
            cout << "\nComputer's turn!" << endl;
            computerMove(board, currentPlayer);
        }
        else {
            cout << "\nPlayer " << currentPlayer << "'s turn." << endl;
            bool captureRequired = hasAnyCapture(board, currentPlayer);
            bool madeCapture = false;

            while (true) {
                if (!readSquare("Enter starting square (e.g. c3): ", r1, c1))
                {
                    cout << "Invalid square!" << endl;
                    continue;
                }
                if (!isCurrentPlayersPiece(board, r1, c1, currentPlayer))
                {
                    cout << "Invalid piece! Select your own piece." << endl;
                    continue;
                }
                showLegalMoves(board, r1, c1, currentPlayer);
                if (!readSquare("Enter destination square (e.g. c4): ", r2, c2))
                {
                    cout << "Invalid square!" << endl;
                    continue;
                }
                if (captureRequired) {
                    if (validcapture(board, r1, c1, r2, c2, currentPlayer)) {
                        makecapture(board, r1, c1, r2, c2);
                        madeCapture = true;
                        break;
                    }
                    cout << "Mandatory capture! Try again." << endl;
                }
                else if (validmove(board, r1, c1, r2, c2, currentPlayer)) {
                    piecemove(board, r1, c1, r2, c2);
                    break;
                }
                else if (validcapture(board, r1, c1, r2, c2, currentPlayer)) {
                    makecapture(board, r1, c1, r2, c2);
                    madeCapture = true;
                    break;
                }
                else {
                    cout << "Invalid move! Try again." << endl;
                }
            }

            char oldPiece = board[r2][c2];
            makeKing(board, r2, c2);
            bool promoted = (oldPiece == 'r' && board[r2][c2] == 'R') ||
                            (oldPiece == 'w' && board[r2][c2] == 'W');

            while (madeCapture && !promoted &&
                   hasFurtherCapture(board, r2, c2, currentPlayer)) {
                cout << "You must capture again with the same piece!" << endl;
                while (true) {
                    cout << "Enter destination row and column (0 to 7): ";
                    cin >> r1 >> c1;
                    if (validcapture(board, r2, c2, r1, c1, currentPlayer)) {
                        oldPiece = board[r2][c2];
                        makecapture(board, r2, c2, r1, c1);
                        r2 = r1;
                        c2 = c1;
                        makeKing(board, r2, c2);
                        if ((oldPiece == 'r' && board[r2][c2] == 'R') ||
                            (oldPiece == 'w' && board[r2][c2] == 'W'))
                            promoted = true;
                        break;
                    }
                    cout << "Invalid capture! Try again." << endl;
                }
            }
        }

        printboard(board);
        char winner = checkWinner(board);
        if (winner != ' ') {
            cout << "Player " << winner << " wins!" << endl;
            break;
        }

        switchTurn(currentPlayer);
        cout << "Do you want to save the game? (y/n): ";
        cin >> saveChoice;
        if (saveChoice == 'y' || saveChoice == 'Y')
            saveGame(board, currentPlayer);
    }
}

int main() {
    int choice;
    char currentPlayer;
    char board[8][8];

    while (true) {
        cout << "\n===== CHECKERS GAME =====" << endl;
        cout << "1. Two Player Game" << endl;
        cout << "2. Play Against Computer" << endl;
        cout << "3. Load Saved Game" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            initilizeboard(board);
            currentPlayer = 'r';
            playGame(board, currentPlayer, false);
        }
        else if (choice == 2) {
            initilizeboard(board);
            currentPlayer = 'r';
            playGame(board, currentPlayer, true);
        }
        else if (choice == 3) {
            if (loadGame(board, currentPlayer)) {
                cout << "Choose game mode:" << endl;
                cout << "1. Two Player Game" << endl;
                cout << "2. Play Against Computer" << endl;
                cin >> choice;
                if (choice == 1) playGame(board, currentPlayer, false);
                else if (choice == 2) playGame(board, currentPlayer, true);
                else cout << "Invalid choice!" << endl;
            }
        }
        else if (choice == 4) {
            cout << "Thank you for playing!" << endl;
            break;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}
