#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <curses.h>

int main(void) {
    int x= 5,y = 5;
    int deltaX = 0, deltaY = 0;
    initscr();
    noecho();
    timeout(100);
    while (1) {
        int ch = getch();
        switch (ch) {
            case 'w': deltaX = 0; deltaY = -1; break;
            case 's': deltaX = 0;deltaY = +1; break;
            case 'a': deltaX = -1;deltaY = 0; break;
            case 'd': deltaX = +1; deltaY = 0;break;
        }
        x += deltaX;
        y += deltaY;
        move(y,x);
        printw("@");
        refresh();
    }
    endwin();
    return 0;
}