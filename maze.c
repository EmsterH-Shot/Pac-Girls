//----------------------------------------------------
// WHEN COMPILING: gcc name_of_file.c -lncurses
//----------------------------------------------------

// Key Functions:
// mvhline(y, x, ch, n) → Draws a horizontal line starting at (y, x) using character ch repeated n times.
// mvvline(y, x, ch, n) → Draws a vertical line starting at (y, x) using character ch repeated n times.
// mvprintw(y, x, "text") → Moves cursor and prints text.

#include <ncurses.h>

int main() {
    initscr();

    int key;
    initscr();
    keypad(stdscr, TRUE); //Arguements: screen, enable/disable (DISABLED BY DEFAULT)
    noecho(); //disables "echoing" what's typed to the screen

    while(key!='q') { //for some reason you have to press q twice to quit... will fix later, want to get basic maze done first!
        clear();

        //drawing the outer 30x30 borders
        mvhline(0,1,'_',29);
        mvhline(31,1,'-',29);
        mvvline(0,0,'|',30);
        mvvline(0,29,'|',30);

        //randomly drawing the 150 food pellets, walls will be drawn around them:
        mvvline(1,1,'.',11);
        mvvline(5,16,'.',7);
        mvvline(5,17,'.',6);
        mvvline(5,18,'.',6);
        mvvline(5,19,'.',6);
        mvhline(9,17,'.',12);
        mvhline(12,16,'.',6); 
        mvvline(13,10,'.',13); //67 pellets so far



        int x, y;
        x = y = 1;
        move(y,x); //moves cursor to upper-left entrance of maze

        key = getch();
    }
    



    

    refresh();
    getch();
    endwin();


    return 0;
}