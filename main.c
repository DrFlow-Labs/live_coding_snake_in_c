#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <curses.h>


#define cols 20
#define rows 20
#define SNAKE_MAX_LENGTH 256
#define foods 10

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
void clear_screen() { refresh(); }// system("cls"); }
void print_board() {
  int x, y;

  for (y = 0; y < rows; y++) {
    for (x = 0; x < cols; x++) {
      //putchar(board[y * cols + x]);
      printw("%c",board[y * cols + x]);
    }
    //putchar('\n');
    printw("\n");
  }
}
struct Snake_part {
  int x, y;
};

struct Snake {
  int length;
  struct Snake_part part[SNAKE_MAX_LENGTH];
};

struct Snake player_snake;

struct Food {
  int x, y;
  int consumed;
};

struct Food food[foods];

void draw_snake() {
  //board[snake_y * cols + snake_x] = '@';
  int i;
  for (i= player_snake.length - 1; i > 0; i--) {
    board[player_snake.part[i].y * cols + player_snake.part[i].x] = '*';
  }
  board[player_snake.part[i].y * cols + player_snake.part[i].x] = '@';
}

void move_snake(int deltaX, int deltaY) {
  int i;

  for (i= player_snake.length - 1; i > 0; i--) {
    player_snake.part[i] = player_snake.part[i - 1];
  }
  player_snake.part[0].x += deltaX;
  player_snake.part[0].y += deltaY;
}

void read_keyboard() {

  int ch = _getch();
  static int deltaX = 0, deltaY =0;
  switch (ch) {
  case 'w':
      deltaX = 0; deltaY = -1;
    break;
  case 's':
      deltaX = 0; deltaY = 1;
    break;
  case 'a':
      deltaX = -1; deltaY = 0;
    break;
  case 'd':
      deltaX = 1; deltaY = 0;
    break;
  }
  move_snake(deltaX, deltaY);
}

void draw_food() {
  int i;
  for (i = 0; i < foods; i++) {
    if (!food[i].consumed) {
      board[food[i].y * cols + food[i].x] = '+';
    }
  }
}

void setup_food() {
  int i;
  for (i = 0; i < foods; i++) {
    food[i].x = rand() % (cols - 2) + 1;
    food[i].y = rand() % (rows - 2) + 1;
    food[i].consumed = 0;
  }
}

void setup_snake() {
  player_snake.length = 1;
  player_snake.part[0].x = rand() % (cols - 2) + 1 ;
  player_snake.part[0].y = rand() % (cols - 2) + 1 ;
  /*
  player_snake.part[0].x = 5;
  player_snake.part[0].y = 5;
  player_snake.part[1].x = 5;
  player_snake.part[1].y = 6;
  player_snake.part[2].x = 5;
  player_snake.part[2].y = 7;
  */
}

void game_rules() {
  int i;
  for (i = 0; i < foods; i++) {
    if (!food[i].consumed) {
      if (food[i].x == player_snake.part[0].x && food[i].y == player_snake.part[0].y) {
        food[i].consumed = 1;
        player_snake.length++;
      }
    }
  }
  if (player_snake.part[0].x == 0 || player_snake.part[0].x == cols-1  ||
      player_snake.part[0].y == 0 || player_snake.part[0].y == rows-1  ) {
        is_game_over = 1;
  }
  for (i = 1; i < player_snake.length; i++) {
    if (player_snake.part[0].x == player_snake.part[i].x &&
        player_snake.part[0].y == player_snake.part[i].y) {
          is_game_over = 1;
    }
  }
}

int main(void) {
  srand(time(NULL));
  initscr();
  noecho();
  timeout(100);
  setup_snake();
  setup_food();
  while (!is_game_over) {
    move(0,0);
    fill_board();
    draw_food();
    draw_snake();
    game_rules();
    clear_screen();
    move(cols, 0);
    printw("Snake Game, Score: %d\n", player_snake.length );
    print_board();
    printf("%d %d\n", player_snake.part[0].x, player_snake.part[0].y );
    printf("%d %d\n", player_snake.part[1].x, player_snake.part[1].y );
    printf("%d %d\n", player_snake.part[2].x, player_snake.part[2].y );
    if (!is_game_over) {
      read_keyboard();
    }
  }
  move(cols, 0);
  printw("Game Over, Final score: %d\n", player_snake.length);

  while (1) {_getch();}
  endwin();
  return 0;
}