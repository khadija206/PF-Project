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
    for (int row=0;row<8;row++) {
        cout<<8-row<<" ";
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
        if (piece=='R' || piece=='w') {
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
        if (validmove(board, r1, c1, r2, c2, current_player))
        {
            piecemove(board, r1, c1, r2, c2);
        }
        else if (validcapture(board, r1, c1, r2, c2, current_player))
        {
            makecapture(board, r1, c1, r2, c2);
        }
        else
        {
            cout<<"Invalid move!Try again"<<endl;
            continue;
        }
        printboard(board);
        if (current_player == 'r') {
            current_player = 'w';
        }
        else
        { current_player = 'r';}
    }
}