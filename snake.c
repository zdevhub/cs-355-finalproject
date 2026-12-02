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

    
    
    
    
    
    
    
    
    return 0;
}