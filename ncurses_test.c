//----------------------------------------------------
// WHEN COMPILING: gcc name_of_file.c -lncurses
//----------------------------------------------------

#include <ncurses.h>

int main() {
    //----------------------------------------------------
    // Reading a char from user and printing it to screen
    //----------------------------------------------------

    /*char letter;

    initscr();
    printw("Press Any Key To Begin"); //ncurses's version of printf()
    refresh(); //refreshes screen so user can see changes

    letter = getch(); //ncurses's version of getchar(), but can also read arrow keys and esc!
    clear(); //clears screen (I guess it kinda resets the screen so nothing appears on it?)

    printw("You pushed: %c", letter);
    refresh();

    getch();
    endwin();*/


    //-----------------------------------------------------------------------
    // Moving where text is printed to the screen (using x and y coordinates)
    //-----------------------------------------------------------------------

    /*int x,y;
    
    initscr();
    clear();

    getyx(stdscr, y, x); //gets current x and y coordinates of cursor. Arguements: screen, int y, int x. (use stdscr since we're just using one screen)
    printw(     "x = %d\n"
                "y = %d",
            x, y);
    refresh();

    y = 5; //5 lines down
    x = 10; //10 lines to the right

    move(y, x); //moves the cursor to our new coordinates next time it's printed to the screen
    printw("I'm over here now!");

    getch();
    endwin();*/



    int key, x, y;

    initscr();
    keypad(stdscr, TRUE); //Arguements: screen, enable/disable (DISABLED BY DEFAULT)
    noecho(); //disables "echoing" what's typed to the screen
    x = y = 5;

    while(key != 'q') {
        clear();
        move(0, 0);
        printw("Press LEFT or RIGHT arrow keys to move, q to QUIT");

        move(y, x);
        printw("O"); //char that will be moved on the screen
        refresh();

        key = getch();
        if(key == KEY_LEFT) { //KEY_LEFT is defined already by ncurses
        x--; //move to the left by 1
        if(x < 0) {
            x = 0; //prevents us from moving outside of the screen
        }
        } else if(key == KEY_RIGHT){
            x++; //move to the right by 1
            if(x > 30) {
                x = 30; //again, prevents us from moving too far to the right, these variables can be modified depending on anticipated size of screen used
            }
        }
    } 

    //end loop/exit program when player presses q:
    endwin();
    return 0;
}

//--------------------------------------------------------------------------------------------------------
// SEE ALSO: AI Overview From Searching "how to print lines to the screen using ncurses" in Edge
//
// Key Functions:
// mvhline(y, x, ch, n) → Draws a horizontal line starting at (y, x) using character ch repeated n times.
// mvvline(y, x, ch, n) → Draws a vertical line starting at (y, x) using character ch repeated n times.
// mvprintw(y, x, "text") → Moves cursor and prints text.
//--------------------------------------------------------------------------------------------------------
