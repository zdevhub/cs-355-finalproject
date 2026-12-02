#include <stdio.h>


int main(){
    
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
    
    
    
    
    
    
    
    
    return 0;
}