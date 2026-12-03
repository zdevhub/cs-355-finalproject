#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
    
    void init_screen(void)
{
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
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

    nodelay(stdscr, FALSE);
    int ch;
    do {
        ch = getch();
    } while (ch != 'r' && ch != 'R' && ch != 'q' && ch != 'Q');
    nodelay(stdscr, TRUE);

    return (ch == 'r' || ch == 'R');
}