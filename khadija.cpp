#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
using namespace std;
bool convertSquare(string sq, int &row, int &col) {
    if(sq.length() != 2) {
        return false;
    }
    char letter = sq[0];
    char number = sq[1];
    if(letter >= 'A' && letter <= 'H'){
        letter = letter + 32;
    }
    if(letter < 'a' || letter > 'h'){
        return false;
    }
    if(number < '1' || number > '8'){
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
    if(firstOk && secondOk){
        return true;
    }
    return false;
}
void readMove(char currentPlayer, int &r1, int &c1, int &r2, int &c2) {
    string str1, str2;
    while (true) {
        cout<< "Player " << currentPlayer << ", enter move (example: c3 d4): ";
        cin>>str1>>str2;
        if(isInputValid(str1, str2, r1, c1, r2, c2)) {
            break;
        }
        cout<<"Invalid input! Enter squares from a1 to h8."<<endl;
    }
}
bool isCurrentPlayersPiece(char board[8][8], int row, int col, char currentPlayer) {
    if(row < 0 || row >= 8 || col < 0 || col >= 8) {
        return false;
    }

    if(board[row][col] == '.' || board[row][col] == ' ') {
        cout << "Invalid move: That square is empty." << endl;
        return false;
    }
    if(currentPlayer == 'r' && board[row][col] != 'r' && board[row][col] != 'R') {
        cout << "Invalid move: That is not your piece." << endl;
        return false;
    }
    if(currentPlayer == 'w' && board[row][col] != 'w' && board[row][col] != 'W') {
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
                    cout<<" -> ";
                    printSquareName(i + (2 * dir), j - 2);
                    cout<<endl;
                }
                if(canCapture(board, i, j, currentPlayer, dir, 1)){
                    printSquareName(i, j);
                    cout << " -> ";
                    printSquareName(i + (2 * dir), j + 2);
                    cout<<endl;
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
            if (piece == ' ') {
                piece = '#';
            }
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
    if (!(fin >> tempPlayer)) {
        cout << "Invalid save file!" << endl;
        return false;
    }
    if (tempPlayer != 'r' && tempPlayer != 'w') {
        cout << "Invalid player data!" << endl;
        return false;
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (!(fin >> tempBoard[i][j])) {
                cout << "File is incomplete!" << endl;
                return false;
            }
            if (tempBoard[i][j] == '#') {
                tempBoard[i][j] = ' ';
            }
            else if (tempBoard[i][j] != '.' &&
                     tempBoard[i][j] != 'r' &&
                     tempBoard[i][j] != 'w' &&
                     tempBoard[i][j] != 'R' &&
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
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = tempBoard[i][j];
        }
    }
    currentPlayer = tempPlayer;
    fin.close();
    cout << "Game loaded successfully!" << endl;
    return true;
}
bool hasAnyCapture(char board[8][8], char currentPlayer) {
    for(int i=0;i<8;i++) {
        for(int j=0;j<8;j++) {
            for(int rowChange=-2;rowChange<=2;rowChange+=4) {
                for(int colChange=-2;colChange<=2;colChange+=4) {
                    if(validcapture(board,i,j,i+rowChange,
                                    j+colChange,currentPlayer)) {
                        return true;
                                    }
                }
            }
        }
    }
    return false;
}
bool hasFurtherCapture(char board[8][8], int row, int col,
                       char currentPlayer) {
    for(int rowChange=-2;rowChange<=2;rowChange+=4) {
        for(int colChange=-2;colChange<=2;colChange+=4) {
            int newRow = row + rowChange;
            int newCol = col + colChange;
            if(validcapture(board,row,col,newRow,newCol,currentPlayer)) {
                return true;
            }
        }
    }
    return false;
}
bool computerMove(char board[8][8], char currentPlayer) {
    int fromRow,fromCol,toRow,toCol;
    bool found = false;
    for(int i=0;i<8 && !found;i++) {
        for(int j=0;j<8 && !found;j++) {
            for(int rowChange=-2;rowChange<=2;rowChange+=4) {
                for(int colChange=-2;colChange<=2;colChange+=4) {
                    int newRow = i + rowChange;
                    int newCol = j + colChange;
                    if(validcapture(board,i,j,newRow,newCol,currentPlayer)) {
                        fromRow = i;
                        fromCol = j;
                        toRow = newRow;
                        toCol = newCol;
                        found = true;
                        break;
                    }
                }
            }
        }
    }
    if(found) {
        makecapture(board,fromRow,fromCol,toRow,toCol);
        makeKing(board,toRow,toCol);
        cout << "Computer made a capture!" << endl;
        while(hasFurtherCapture(board,toRow,toCol,currentPlayer)) {
            bool nextFound = false;
            for(int rowChange=-2;rowChange<=2 && !nextFound;rowChange+=4) {
                for(int colChange=-2;colChange<=2;colChange+=4) {
                    int newRow = toRow + rowChange;
                    int newCol = toCol + colChange;
                    if(validcapture(board,toRow,toCol,newRow,newCol,currentPlayer)) {
                        makecapture(board,toRow,toCol,newRow,newCol);
                        toRow = newRow;
                        toCol = newCol;
                        makeKing(board,toRow,toCol);
                        nextFound = true;
                        break;
                    }
                }
            }
            if(!nextFound) {
                break;
            }
        }
        return true;
    }
    for(int i=0;i<8;i++) {
        for(int j=0;j<8;j++) {
            for(int rowChange=-1;rowChange<=1;rowChange+=2) {
                for(int colChange=-1;colChange<=1;colChange+=2) {
                    int newRow = i + rowChange;
                    int newCol = j + colChange;
                    if(validmove(board,i,j,newRow,newCol,currentPlayer)) {
                        piecemove(board,i,j,newRow,newCol);
                        makeKing(board,newRow,newCol);
                        cout << "Computer made a move!" << endl;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
bool hasPieces(char board[8][8], char player) {
    for(int i=0;i<8;i++) {
        for(int j=0;j<8;j++) {
            if(player == 'r' &&
               (board[i][j] == 'r' || board[i][j] == 'R')) {
                return true;
               }
            if(player == 'w' &&
               (board[i][j] == 'w' || board[i][j] == 'W')) {
                return true;
               }
        }
    }
    return false;
}
bool hasLegalMove(char board[8][8], char currentPlayer) {
    for(int i=0;i<8;i++) {
        for(int j=0;j<8;j++) {
            for(int rowChange=-2;rowChange<=2;rowChange++) {
                for(int colChange=-2;colChange<=2;colChange++) {
                    if(rowChange == 0 || colChange == 0) {
                        continue;
                    }
                    int newRow = i + rowChange;
                    int newCol = j + colChange;
                    if(abs(rowChange) == 1 && abs(colChange) == 1) {
                        if(validmove(board,i,j,newRow,newCol,currentPlayer)) {
                            return true;
                        }
                    }
                    if(abs(rowChange) == 2 && abs(colChange) == 2) {
                        if(validcapture(board,i,j,newRow,newCol,currentPlayer)) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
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
void playGame(char board[8][8], char &currentPlayer, bool vsComputer) {
    int r1,c1,r2,c2;
    char saveChoice;
    while(true) {
        printboard(board);
        displayPieceStatus(board);
        if(!hasPieces(board,currentPlayer) ||
           !hasLegalMove(board,currentPlayer)) {
            if(currentPlayer == 'r') {
                cout << "White wins!" << endl;
            }
            else {
                cout << "Red wins!" << endl;
            }
            break;
        }
        if(vsComputer && currentPlayer == 'w') {
            cout << "\nComputer's turn!" << endl;
            computerMove(board,currentPlayer);
        }
        else {
            cout << "\nPlayer " << currentPlayer << "'s turn." << endl;
            bool captureRequired = hasAnyCapture(board,currentPlayer);
            while(true) {
                cout << "Enter starting row and column: ";
                cin >> r1 >> c1;
                cout << "Enter destination row and column: ";
                cin >> r2 >> c2;
                if(captureRequired) {
                    if(validcapture(board,r1,c1,r2,c2,currentPlayer)) {
                        makecapture(board,r1,c1,r2,c2);
                        makeKing(board,r2,c2);
                        break;
                    }
                    else {
                        cout << "Mandatory capture! Try again." << endl;
                    }
                }
                else if(validmove(board,r1,c1,r2,c2,currentPlayer)) {
                    piecemove(board,r1,c1,r2,c2);
                    makeKing(board,r2,c2);
                    break;
                }
                else if(validcapture(board,r1,c1,r2,c2,currentPlayer)) {
                    makecapture(board,r1,c1,r2,c2);
                    makeKing(board,r2,c2);
                    break;
                }
                else {
                    cout << "Invalid move! Try again." << endl;
                }
            }
            while(hasFurtherCapture(board,r2,c2,currentPlayer)) {
                cout << "You must capture again with the same piece!" << endl;
                while(true) {
                    cout << "Enter destination row and column: ";
                    cin >> r1 >> c1;
                    if(validcapture(board,r2,c2,r1,c1,currentPlayer)) {
                        makecapture(board,r2,c2,r1,c1);
                        r2 = r1;
                        c2 = c1;
                        makeKing(board,r2,c2);
                        break;
                    }
                    else {
                        cout << "Invalid capture! Try again." << endl;
                    }
                }
            }
        }
        printboard(board);
        switchTurn(currentPlayer);
        cout << "Do you want to save the game? (y/n): ";
        cin >> saveChoice;
        if(saveChoice == 'y' || saveChoice == 'Y') {
            saveGame(board,currentPlayer);
        }
    }
}
int main() {
    int choice;
    char currentPlayer;
    char board[8][8];
    while(true) {
        cout << "\n===== CHECKERS GAME =====" << endl;
        cout << "1. Two Player Game" << endl;
        cout << "2. Play Against Computer" << endl;
        cout << "3. Load Saved Game" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        if(choice == 1) {
            initilizeboard(board);
            currentPlayer = 'r';
            playGame(board,currentPlayer,false);
        }
        else if(choice == 2) {
            initilizeboard(board);
            currentPlayer = 'r';

            playGame(board,currentPlayer,true);
        }
        else if(choice == 3) {
            if(loadGame(board,currentPlayer)) {
                cout << "Choose game mode:" << endl;
                cout << "1. Two Player Game" << endl;
                cout << "2. Play Against Computer" << endl;
                cin >> choice;
                if(choice == 1) {
                    playGame(board,currentPlayer,false);
                }
                else if(choice == 2) {
                    playGame(board,currentPlayer,true);
                }
            }
        }
        else if(choice == 4) {
            cout << "Thank you for playing!" << endl;
            break;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}


