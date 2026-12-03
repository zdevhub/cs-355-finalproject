#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_W     40
#define BOARD_H     20
#define MAX_LEN     (BOARD_W * BOARD_H)
#define START_LEN   3
#define START_DELAY 150   /* ms per tick */
#define MIN_DELAY   50


    
    void init_screen(void)
{
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    /* getch() returns ERR when no key is waiting, so the game keeps ticking */
    nodelay(stdscr, TRUE);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_GREEN, COLOR_BLACK);   /* snake */
        init_pair(2, COLOR_RED, COLOR_BLACK);     /* food */
        init_pair(3, COLOR_YELLOW, COLOR_BLACK);  /* border/text */
    }
}

void close_screen(void)
{
    endwin();
}
void draw_border(void)
{
    attron(COLOR_PAIR(3));

    mvaddch(0, 0, '+');
    mvaddch(0, BOARD_W + 1, '+');
    mvaddch(BOARD_H + 1, 0, '+');
    mvaddch(BOARD_H + 1, BOARD_W + 1, '+');

    for (int x = 1; x <= BOARD_W; x++) {
        mvaddch(0, x, '-');
        mvaddch(BOARD_H + 1, x, '-');
    }
    for (int y = 1; y <= BOARD_H; y++) {
        mvaddch(y, 0, '|');
        mvaddch(y, BOARD_W + 1, '|');
    }

    attroff(COLOR_PAIR(3));
}
    
    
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

void handle_input(Game *g);
int hits_wall(Point p);
int hits_self(const Snake *s, Point p, int grow);
void draw_paused(void);
int game_over_screen(const Game *g);

////////// Food drop/set up new game //////////

int on_snake(const Snake *s, int x, int y)
{
    for (int i = 0; i < s->length; i++) {
        if (s->body[i].x == x && s->body[i].y == y)
            return 1;
    }
    return 0;
}

void place_food(Game *g)
{
    int x, y;
    do {
        x = rand() % BOARD_W;
        y = rand() % BOARD_H;
    } while (on_snake(&g->snake, x, y));

    g->food.x = x;
    g->food.y = y;
}

void init_game(Game *g)
{
    g->snake.length = START_LEN;
    g->snake.dir = RIGHT;

    int cx = BOARD_W / 2;
    int cy = BOARD_H / 2;
    for (int i = 0; i < START_LEN; i++) {
        g->snake.body[i].x = cx - i;
        g->snake.body[i].y = cy;
    }

    g->score = 0;
    g->delay = START_DELAY;
    g->game_over = 0;
    g->paused = 0;
    g->quit = 0;

    place_food(g);
}

////// Game draw and screen functions //////

void draw_game(const Game *g)

{
    // erase(), not clear(): clear() forces a full repaint and flickers
    erase();
    draw_border();

    attron(COLOR_PAIR(2));
    mvaddch(g->food.y + 1, g->food.x + 1, '*');
    attroff(COLOR_PAIR(2));

    attron(COLOR_PAIR(1));
    for (int i = 0; i < g->snake.length; i++) {
        char c = (i == 0) ? '@' : 'o';
        mvaddch(g->snake.body[i].y + 1, g->snake.body[i].x + 1, c);
    }
    attroff(COLOR_PAIR(1));

    attron(COLOR_PAIR(3));
    mvprintw(BOARD_H + 2, 0, "Score: %d   Length: %d", g->score, g->snake.length);
    mvprintw(BOARD_H + 3, 0, "Arrows/WASD move  P pause  Q quit");
    attroff(COLOR_PAIR(3));

    refresh();
}

//// Body shift/head shift

Point next_head(const Snake *s)
{
    Point p = s->body[0];
    switch (s->dir) {
        case UP:    p.y--; break;
        case DOWN:  p.y++; break;
        case LEFT:  p.x--; break;
        case RIGHT: p.x++; break;
    }
    return p;
}

/* grow = 1 keeps the tail where it was, so the snake gets one longer */
void move_snake(Snake *s, Point head, int grow)
{
    if (grow && s->length < MAX_LEN)
        s->length++;

    // walk tail to head, otherwise body[i-1] is overwritten before it is copied
        for (int i = s->length - 1; i > 0; i--)
        s->body[i] = s->body[i - 1];

    s->body[0] = head;
}

////// Game tick functions //////

void update_game(Game *g)
{
    Point head = next_head(&g->snake);
    int eating = (head.x == g->food.x && head.y == g->food.y);

    if (hits_wall(head) || hits_self(&g->snake, head, eating)) {
        g->game_over = 1;
        return;
    }

    move_snake(&g->snake, head, eating);

    if (eating) {
        g->score += 10;
        if (g->delay > MIN_DELAY)
            g->delay -= 5;
            // on a full board place_food() would loop forever looking for a free cell
        if (g->snake.length < MAX_LEN)
            place_food(g);
    }
}

////// Main loop and input handling //////

int main(void)
{
    srand((unsigned)time(NULL));
    init_screen();

    Game g;
    int play = 1;

    while (play) {
        init_game(&g);

        while (!g.game_over && !g.quit) {
            handle_input(&g);

            if (g.paused) {
                draw_game(&g);
                draw_paused();
                napms(100); // keep sleeping or the paused loop spins the CPU
                continue;
            }

            update_game(&g);
            draw_game(&g);
            napms(g.delay);
        }

        if (g.quit)
            play = 0;
        else
            play = game_over_screen(&g);
    }

    close_screen();
    return 0;
}

void handle_input(Game *g)
{
    int ch = getch();
    if (ch == ERR)
        return;

    Direction d = g->snake.dir;

    switch (ch) {
        case KEY_UP:    case 'w': case 'W': if (d != DOWN)  g->snake.dir = UP;    break;
        case KEY_DOWN:  case 's': case 'S': if (d != UP)    g->snake.dir = DOWN;  break;
        case KEY_LEFT:  case 'a': case 'A': if (d != RIGHT) g->snake.dir = LEFT;  break;
        case KEY_RIGHT: case 'd': case 'D': if (d != LEFT)  g->snake.dir = RIGHT; break;
        case 'p': case 'P': g->paused = !g->paused; break;
        case 'q': case 'Q': g->quit = 1; break;
    }

    /* drop any extra keys so presses don't stack up */
    flushinp();
}    

int hits_wall(Point p)
{
    return p.x < 0 || p.x >= BOARD_W || p.y < 0 || p.y >= BOARD_H;
}

int hits_self(const Snake *s, Point p, int grow)
{
    /* if we're not growing, the tail moves out of the way this tick */
    int check_len = grow ? s->length : s->length - 1;

    for (int i = 0; i < check_len; i++) {
        if (s->body[i].x == p.x && s->body[i].y == p.y)
            return 1;
    }
    return 0;
}

void draw_paused(void)
{
    attron(COLOR_PAIR(3) | A_BOLD);
    mvprintw(BOARD_H / 2 + 1, BOARD_W / 2 - 2, "PAUSED");
    attroff(COLOR_PAIR(3) | A_BOLD);
    refresh();
}

int game_over_screen(const Game *g)
{
    int row = BOARD_H / 2;
    int col = BOARD_W / 2 - 8;

    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(row,     col, "    GAME OVER     ");
    attroff(COLOR_PAIR(2) | A_BOLD);
    attron(COLOR_PAIR(3));
    mvprintw(row + 1, col, "  Final score: %-3d", g->score);
    mvprintw(row + 2, col, " R restart  Q quit");
    attroff(COLOR_PAIR(3));
    refresh();

    // block until R or Q; nodelay goes back below for the next game
    nodelay(stdscr, FALSE);
    int ch;
    do {
        ch = getch();
    } while (ch != 'r' && ch != 'R' && ch != 'q' && ch != 'Q');
    nodelay(stdscr, TRUE);

    return (ch == 'r' || ch == 'R');
}