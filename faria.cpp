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
            if (piece == 'r') {
                redcount++;
            }
            else if (piece == 'w') {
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
    if (board[from_row][from_col] != current_player)
    {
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
    if (col_difference==-1 || row_difference==1) {
        if (current_player=='r' && row_difference==-1) {
            return true;
        }
        if (current_player=='w' && col_difference==1) {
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


int main() {
initilizeboard(board);
    printboard(board);
    return 0;
}