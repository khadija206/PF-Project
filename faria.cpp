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
            board[row][col] = '.';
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
            if (darksquare(row,col)) {
                cout<<" "<<piece<<" ";
            }
            else { cout<<" . "; }
        }
        cout<<" "<<8-row<<endl;
    }
    cout<<endl<<"RED pieces="<<redcount<<endl;
    cout<<"BLUE pieces="<<whitecount<<endl;
}
int main() {
initilizeboard(board);
    printboard(board);
    return 0;
}