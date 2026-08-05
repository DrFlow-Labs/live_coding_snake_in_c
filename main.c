#include <conio.h>

#include <stdio.h>
#include <stdlib.h>

#define cols 20
#define rows 20

char board[rows * cols];
int is_game_over = 0;
int snake_x = 5, snake_y = 5;

void fill_board() {
  int x, y;
  for (y = 0; y < rows; y++) {
    for (x = 0; x < cols; x++) {
      if (x == 0 || x == cols - 1 || y == 0 || y == rows - 1) {
        board[y * cols + x] = '#';
      } else {
        board[y * cols + x] = ' ';
      }
    }
  }
}
void clear_screen() { system("cls"); }
void print_board() {
  int x, y;
  clear_screen();
  for (y = 0; y < rows; y++) {
    for (x = 0; x < cols; x++) {
      putchar(board[y * cols + x]);
    }
    putchar('\n');
  }
}
void draw_snake() { board[snake_y * cols + snake_x] = '@'; }
void move_snake(int deltaX, int deltaY) {
  snake_x += deltaX;
  snake_y += deltaY;
}
void read_keyboard() {
  int ch = _getch();
  switch (ch) {
  case 'w':
    move_snake(0, -1);
    break;
  case 's':
    move_snake(0, 1);
    break;
  case 'a':
    move_snake(-1, 0);
    break;
  case 'd':
    move_snake(1, 0);
    break;
  }
}

int main(void) {
  while (!is_game_over) {
    fill_board();
    draw_snake();
    print_board();
    read_keyboard();
  }
  return 0;
}
