#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_W     40
#define BOARD_H     20
#define MAX_LEN     (BOARD_W * BOARD_H)
#define START_LEN   3
#define START_DELAY 150   /* ms per tick */
#define MIN_DELAY   50

typedef enum { UP, DOWN, LEFT, RIGHT } Direction;

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point body[MAX_LEN];   /* body[0] is the head */
    int length;
    Direction dir;
} Snake;

typedef struct {
    Snake snake;
    Point food;
    int score;
    int delay;
    int game_over;
    int paused;
    int quit;
} Game;