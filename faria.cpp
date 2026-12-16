#include<iostream>
#include<iomanip>
using namespace std;
const int Size = 8;
char board[Size][Size];
bool darksquare(int row , int col) {
return (col+row) % 2==1;
}
void initilizeboard(char board[8][8]) {
    for (int row=0;row<8;row++) {
        for (int col=0;col<8;col++) {
            if (darksquare(row, col))
            {
                board[row][col] = '.';
            }
            else
            {
                board[row][col] = ' ';
            }
        }
    }
    for (int row=0;row<3;row++) {
        for (int col=0;col<8;col++) {
            if (darksquare(row,col)) {
                board[row][col] = 'w';
            }
        }

    }
    for (int row=5;row<8;row++) {
        for (int col=0;col<8;col++) {
            if (darksquare(row,col)) {
                board[row][col] = 'r';
            }
        }
    }

}
void printboard(char board[8][8]) {
    int redcount=0;
    int whitecount=0;
    cout<<"   a  b  c  d  e  f  g  h "<<endl;
    for (int row=7;row>=0;row--) {
        cout<<" " <<8-row<<" ";
        for (int col=0;col<8;col++) {
            char piece = board[row][col];
            if (piece == 'r' || piece=='R') {
                redcount++;
            }
            else if (piece == 'w' || piece=='W') {
                whitecount++;
            }
            cout<<" "<<piece<<" ";
        }
        cout<<" "<<8-row<<endl;
    }
    cout<<endl<<"RED pieces="<<redcount<<endl;
    cout<<"white pieces="<<whitecount<<endl;
}
bool validmove(char board[8][8],int from_row,int from_col,int to_row,int to_col,char current_player) {
    if (from_row< 0 || from_row>= 8 ||from_col< 0 ||from_col>= 8 ||
        to_row<0 ||to_row>= 8 || to_col< 0 || to_col>= 8)
    {
        return false;
    }
    char piece= board[from_row][from_col];
    if (current_player=='r' && piece!='r' && piece!='R')
    {
        return false;
    }
    if (current_player=='w' && piece!='w' && piece!='W') {
        return false;
    }
    if (board[to_row][to_col] != '.')
    {
        return false;
    }
    if (!darksquare(to_row,to_col))
    {
        return false;
    }
int row_difference=to_row-from_row;
    int col_difference=to_col-from_col;
    if (col_difference==-1 || col_difference==1) {
        if (piece=='R' || piece=='W') {
            if (row_difference==1 || row_difference==-1) {
                return true;
            }
        }
        if (current_player=='r' && row_difference==-1) {
            return true;
        }
        if (current_player=='w' && row_difference==1) {
            return true;
        }
    }
    return false;
}
void piecemove(char board[8][8],int from_row, int from_col,int to_row, int to_col)
{
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = '.';
}

bool validcapture(char board[8][8],int from_row,int from_col,int to_row,int to_col,char current_player) {
    if (from_row< 0 || from_row>= 8 || from_col< 0 ||from_col>= 8 || to_row<0 ||to_row>= 8 || to_col< 0 || to_col>= 8) {
        return false;
    }
    char piece= board[from_row][from_col];
    if (current_player=='r' && piece!='r' && piece!='R') {
        return false;
    }
    if (current_player=='w' && piece!='w' && piece!='W') {
        return false;
    }
    int row_difference=to_row-from_row;
    int col_difference=to_col-from_col;
    if ((row_difference!=2&& row_difference!=-2 )|| (col_difference!=2 &&col_difference!=-2)) {
        return false;
    }
    if (piece=='r' && row_difference!=-2) {
        return false;
    }
    if (piece=='w' && row_difference!=2) {
        return false;
    }
    int midrow= (from_row+to_row)/2;
    int midcol= (from_col+to_col)/2;
    char opponent1 =(current_player=='r')?'w':'r';
    char opponent2= (current_player=='r')?'W':'R';
    if (board[midrow][midcol] != opponent1 && board[midrow][midcol] != opponent2) {
        return false;
    }
    if (board[to_row][to_col] != '.') {
        return false;
    }
    return true;
}
void makecapture(char board[8][8],int from_row,int from_col,int to_row,int to_col) {
    int midrow= (from_row+to_row)/2;
    int midcol= (from_col+to_col)/2;
    board[midrow][midcol] = '.';
    board[to_row][to_col] =board[from_row][from_col];
    board[from_row][from_col] = '.';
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

void makeKing(char board[8][8],int row ,int col) {
    if (board[row][col]== 'r' && row==0) {
        board[row][col]='R';
    }
    else if (board[row][col]=='w' && row==7) {
        board[row][col]='W';
    }
}
bool againCapture(char board[8][8],int row,int col,char current_player) {
    if (validcapture(board,row,col,row-2,col-2,current_player)) {
        return true;
    }
    if (validcapture(board,row,col,row-2,col+2,current_player)) {
        return true;
    }
    if (validcapture(board,row,col,row+2,col-2,current_player)) {
        return true;
    }
    if (validcapture(board,row,col,row+2,col+2,current_player)) {
        return true;
    }
    return false;
}
void multijump(char board[8][8], int &row, int &col, char current_player) {
    while (againCapture(board, row, col, current_player))
    {
        int next_row, next_col;
        cout<<"Another capture is possible"<<endl;
        cout<<"Enter next destination row and column: ";
        cin>>next_row>>next_col;
        if (!validcapture(board, row, col, next_row, next_col, current_player))
        {
            cout<<"Invalid capture,Try again."<<endl;
            continue;
        }
        char old_piece = board[row][col];
        makecapture(board, row, col, next_row, next_col);
        row=next_row;
        col=next_col;
        makeKing(board, row, col);
        printboard(board);
        if ((old_piece == 'r' && board[row][col] == 'R') ||
            (old_piece == 'w' && board[row][col] == 'W'))
        {
            cout << "Piece became a king. Turn ends!" << endl;
            break;
        }
    }
}
bool hasPieces(char board[8][8], char player)
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            if (player == 'r' &&
                (board[row][col] == 'r' || board[row][col] == 'R'))
            {
                return true;
            }
            if (player == 'w' &&
                (board[row][col] == 'w' || board[row][col] == 'W'))
            {
                return true;
            }
        }
    }
    return false;
}

bool hasAnyLegalMove(char board[8][8], char player)
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            if ((player =='r' &&(board[row][col]=='r' || board[row][col] == 'R')) ||
                (player == 'w' && (board[row][col] == 'w' || board[row][col] == 'W')))
            {
                for (int new_row = 0; new_row < 8; new_row++)
                {
                    for (int new_col = 0; new_col < 8; new_col++)
                    {
                        if (validmove(board, row, col, new_row, new_col, player) ||
                            validcapture(board, row, col, new_row, new_col, player))
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }

    return false;
}

char checkWinner(char board[8][8])
{
    if (!hasPieces(board, 'r') || !hasAnyLegalMove(board, 'r'))
    {
        return 'w';
    }
    if (!hasPieces(board, 'w') || !hasAnyLegalMove(board, 'w'))
    {
        return 'r';
    }
    return ' ';
}
bool hasAnyCapture(char board[8][8], char player)
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            if ((player == 'r' &&(board[row][col] == 'r' || board[row][col] == 'R')) ||(player == 'w' &&
            (board[row][col] == 'w' || board[row][col] == 'W')))
            {
                if (againCapture(board, row, col, player))
                {
                    return true;
                }
            }
        }
    }
    return false;
}
int main() {
initilizeboard(board);
    printboard(board);
    char current_player='r';
    int r1,r2,c1,c2;
    while (true) {
        cout<<"Current Player: "<<current_player<< endl;
        cout<<"Enter starting row and column: ";
        cin>>r1>>c1;
        cout<<"Enter destination row and column: ";
        cin>>r2>>c2;
        bool captureRequired = hasAnyCapture(board, current_player);
        if (validcapture(board, r1, c1, r2, c2, current_player))
        {
            char old_piece = board[r1][c1];
            makecapture(board, r1, c1, r2, c2);
            int current_row = r2;
            int current_col = c2;
            makeKing(board, current_row, current_col);
            bool promoted =
                (old_piece == 'r' && board[current_row][current_col] == 'R') ||
                (old_piece == 'w' && board[current_row][current_col] == 'W');
            if (!promoted)
            {
                multijump(board, current_row, current_col, current_player);
            }
            else
            {
                cout << "Piece became a king. Turn ends!" << endl;
            }
        }
        else if (validmove(board, r1, c1, r2, c2, current_player))

        {
            piecemove(board, r1, c1, r2, c2);
            makeKing(board, r2, c2);
        }
        else
        {
            if (captureRequired)
            {
                cout<<"A capture is compulsory,You must capture."<<endl;
            }
            else
            {
                cout<<"Invalid move!Try again."<<endl;
            }
            continue;
        }
        printboard(board);
        char winner = checkWinner(board);

        if (winner != ' ')
        {
            cout << "\nPlayer "<<winner<<" wins!"<<endl;
            break;
        }
        if (current_player == 'r') {
            current_player = 'w';
        }
        else
        { current_player = 'r';}
    }
}