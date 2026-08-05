#include <stdio.h>

#define cols 20
#define rows 20

char board[rows * cols];

void fill_board() {
    int x,y;
    for (y = 0; y < rows; y++) {
        for (x = 0; x < cols; x++) {
            if (x==0||x==cols-1||y==0||y==rows-1) {
                board[y * cols + x] = '#';
            }
        }
    }
}
void print_board() {
    int x,y;
    for (y = 0; y < rows; y++) {
        for (x = 0; x < cols; x++) {
            putchar(board[y * cols + x]);
        }
        putchar('\n');
    }
}
int main(void) {
    fill_board();
    print_board();
    return 0;
}
