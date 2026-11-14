//----------------------------------------------------------------------------------------------------
// WHEN COMPILING: gcc name_of_file.c -lncurses
// ALSO if you're running something with ncurses locally, make sure you install the ncurses library.
//----------------------------------------------------------------------------------------------------

// Key Functions:
// mvhline(y, x, ch, n) → Draws a horizontal line starting at (y, x) using character ch repeated n times.
// mvvline(y, x, ch, n) → Draws a vertical line starting at (y, x) using character ch repeated n times.
// mvprintw(y, x, "text") → Moves cursor and prints text.

#include <ncurses.h>

int main() {
    initscr();

    //drawing the outer 30x30 borders
    mvhline(0,1,'-',29);
    mvhline(31,1,'-',29);
    mvvline(0,0,'|',30);
    mvvline(0,31,'|',30);

    refresh();
    getch();
    endwin();


    return 0;
}