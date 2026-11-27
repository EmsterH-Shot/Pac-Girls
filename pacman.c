//----------------------------------------------------
// WHEN COMPILING: gcc name_of_file.c -lncurses
//----------------------------------------------------

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
//#include <stdbool.h> //commenting this out for now, looks like we may not need it

//Pacman starts at the top left corner (0, 0)
int pacY = 0; //pacman at y=0
int pacX = 0; //pacman at x=0

//declaring some global variables: (Emily Hendershot)
char direction = 'S'; //pacman starts game moving down until player changes direction or hits a wall
int hundredthSecs = 0; //sets hundredth-second timer to 0
int dot_count; //number of Pac Dots

void pacMoveEat(char maze[30][30], int key);//function prototype

void ghostsPlace(); //function prototype (Emily Hendershot)

void gameDraw(); //function prototype (Emily Hendershot)

void ghostMvt(); //function prototype (Emily Hendershot)

//the maze array: (Emily Hendershot)
char maze[30][30] = {
    //   0   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15  16  17  18  19  20  21  22  23  24  25  26  27  28  29
/*0*/ {' ',' ',' ',' ',' ',' ','.',' ','.',' ','.',' ','.',' ','.',' ',' ',' ',' ',' ',' ',' ','.',' ','.',' ','.',' ','.',' '},
/*1*/ {' ','|',' ',' ',' ','|',' ','.',' ','.',' ','.',' ','.',' ','|','|',' ',' ',' ','|','|',' ','.',' ','.',' ','.',' ','.'},
/*2*/ {' ','|',' ',' ',' ','|','.',' ','.',' ','.',' ','.',' ','.','|','|',' ',' ',' ','|','|','.',' ','.',' ','.',' ','.',' '},
/*3*/ {' ','|',' ',' ',' ','|',' ','.',' ','.',' ','.',' ','.',' ','|','|',' ',' ',' ','|','|',' ','.',' ','.',' ','.',' ','.'},
/*4*/ {' ','|',' ',' ',' ','|','.',' ','.',' ','.',' ','.',' ','.','|','|',' ',' ',' ','|','|','.',' ','.',' ','.',' ','.',' '},
/*5*/ {' ','|',' ',' ',' ','|',' ','.',' ','.',' ','.',' ','.',' ','|','|',' ','.',' ','|','|',' ','.',' ','.',' ','.',' ','.'},
/*6*/ {' ','|',' ','-','-','|','.',' ','.',' ','.',' ','.',' ','.','|','|',' ',' ',' ','|','|','.',' ','.',' ','.',' ','.',' '},
/*7*/ {' ','|','.',' ',' ','|',' ','.',' ','.',' ','.',' ','.',' ','|','|',' ',' ',' ','|','|',' ','.',' ','.',' ','.',' ','.'},
/*8*/ {' ','|','-','-',' ','|',' ',' ','|','-','-','-','|',' ',' ','|','|',' ',' ',' ','|','|',' ',' ',' ','|','-',' ','-','|'},
/*9*/ {' ','|',' ',' ',' ','|',' ',' ',' ',' ','.',' ','|',' ',' ','|','|',' ',' ',' ','|','|',' ',' ',' ','|',' ',' ',' ','|'},
/*10*/{' ','|',' ',' ',' ','|',' ',' ','|',' ',' ',' ',' ',' ',' ','|','|',' ',' ',' ','|','|',' ',' ',' ','|',' ',' ',' ','|'},
/*11*/{' ','|',' ',' ',' ','|',' ',' ','|','-','-','-','|',' ',' ','|','|',' ',' ',' ','|','|',' ',' ',' ','|',' ','.',' ','|'},
/*12*/{' ','|',' ',' ',' ','|',' ',' ','|',' ',' ',' ',' ',' ',' ','|','|',' ',' ',' ','|','|',' ',' ',' ','|',' ',' ',' ','|'},
/*13*/{' ','|',' ',' ',' ','|',' ',' ','|',' ',' ',' ',' ',' ',' ','|','|',' ',' ',' ','|','|',' ',' ',' ','|',' ',' ',' ','|'},
/*14*/{' ','|',' ',' ',' ','|',' ',' ','|','-','-','-','-',' ',' ','|','|',' ',' ',' ','|','|',' ',' ',' ','|','-',' ','-','|'},
/*15*/{' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
/*16*/{' ','|',' ',' ',' ','|','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','|','|','.',' ','.',' ','.',' ','.','|'},
/*17*/{' ','|',' ',' ',' ','|',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.','|','|',' ','.',' ','.',' ','.',' ','|'},
/*18*/{' ','|',' ',' ',' ','|','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','|','|','.',' ','.',' ','.',' ','.','|'},
/*19*/{'.','|',' ',' ',' ','|',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.','|','|',' ','.',' ','.',' ','.',' ','|'},
/*20*/{' ','|',' ',' ',' ','|','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','|','|','.',' ','.',' ','.',' ','.','|'},
/*21*/{' ','|',' ',' ',' ','|',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.','|','|',' ','.',' ','.',' ','.',' ','|'},
/*22*/{' ','|',' ',' ','.','|','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','.',' ','|','|','.',' ','.',' ','.',' ','.','|'},
/*23*/{' ','|',' ','|',' ','|',' ',' ','|','-',' ','-','|',' ',' ','|','-','-','|',' ','|','|',' ',' ',' ','|','-',' ','-','|'},
/*24*/{' ','|',' ','|',' ','|',' ',' ','|',' ',' ',' ','|',' ',' ','|',' ',' ','|',' ','|','|',' ',' ',' ','|',' ',' ',' ','|'},
/*25*/{' ','|',' ','|',' ','|',' ',' ','|',' ',' ',' ','|',' ',' ','|',' ',' ',' ',' ','|','|',' ',' ',' ','|',' ',' ',' ','|'},
/*26*/{' ','|',' ','|',' ','|',' ',' ','|',' ','.',' ','|',' ',' ','|',' ',' ',' ',' ','|','|',' ',' ',' ','|',' ','.',' ','|'},
/*27*/{' ','|',' ','|',' ','|',' ',' ','|',' ',' ',' ','|',' ',' ','|',' ',' ',' ',' ','|','|',' ',' ',' ','|',' ',' ',' ','|'},
/*28*/{' ','|','-','|','-','|',' ',' ','|','-',' ','-','|',' ',' ','|',' ',' ',' ',' ','|','|',' ',' ',' ','|','-',' ','-','|'},
/*29*/{' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
};   

//declaring global ghost coordinate variables: (Emily Hendershot)
int ghost1_x, ghost1_y, ghost2_x, ghost2_y, ghost3_x, ghost3_y, ghost4_x, ghost4_y;
int new_ghost1_x, new_ghost1_y, new_ghost2_x, new_ghost2_y, new_ghost3_x, new_ghost3_y, new_ghost4_x, new_ghost4_y;

int main() {
    //standard ncurses setup: (Emily Hendershot)
    initscr();
    int key;
    keypad(stdscr, TRUE); //enables keyboard input
    noecho(); //disables "echoing" what's typed to the screen

    ghostsPlace(); //ghosts are placed (Emily Hendershot)

    //----------------------------------------------------
    // MAIN GAME LOOP (while loop by Emily Hendershot)
    // In order to have a good response time between
    // player input and visual changes in the game, 
    // getch() is called every 0.01 seconds.
    //----------------------------------------------------
    while(1) {
        nodelay(stdscr, TRUE); //loop continues regardless of player input (Emily Hendershot)

        gameDraw(); //draws maze in its current state (Emily Hendershot)

        //~~~~~PACMAN SPAWN~~~~~
        move(pacY + 1, pacX + 1); //start at top left corner
        addch('P'); //PACMAN
        refresh(); //apply changes
        key = getch();
        pacMoveEat(maze, key); //pass key to function~

        //ghosts spawn: (Emily Hendershot)
        move(ghost1_y + 1,ghost1_x + 1);
        printw("G");
        move(ghost2_y + 1,ghost2_x + 1);
        printw("G");
        move(ghost3_y + 1,ghost3_x + 1);
        printw("G");
        move(ghost4_y + 1,ghost4_x + 1);
        printw("G");
        refresh();
        
        //----------------------------------------------------
        // HALF-SECOND VISUAL UPDATE (Emily Hendershot)
        // Every half second, the positions of Pacman and
        // the ghosts and the number of Pac Dots remaining
        // are updated for the player to see.
        //----------------------------------------------------
        if(hundredthSecs >= 50) {
            //----------------------------------------------------
            // GAME OVER CHECK: (Emily Hendershot)
            // Checks if a ghost is in the same position as
            // Pacman. If so, the game ends with a GAME OVER
            // message.
            //----------------------------------------------------
            if(((ghost1_x==pacX) && (ghost1_y == pacY)) || ((ghost2_x==pacX) && (ghost2_y == pacY)) ||
                    ((ghost3_x==pacX) && (ghost3_y == pacY)) || ((ghost4_x==pacX) && (ghost4_y == pacY)))
            {
                nodelay(stdscr, FALSE);
                clear();
                move(15,15);
                printw("GAME OVER");
                move(20,15);
                printw("Press ANY KEY to QUIT");
                refresh();
                key = getch();
                endwin();
                return 0;
            }

            //----------------------------------------------------
            // WINNING CHECK: (Emily Hendershot)
            // Checks if the number of Pac Dots remaining is
            // zero. If so, the game ends with a WINNING message.
            //----------------------------------------------------
            if(dot_count == 0) {
                nodelay(stdscr, FALSE);
                clear();
                move(15,15);
                printw("CONGRATS, YOU WON!");
                move(20,15);
                printw("Press ANY KEY to QUIT");
                refresh();
                key = getch();
                endwin();
                return 0;
            }

            ghostMvt(); //ghosts move (Emily Hendershot)
            
            //moves player in new direction based on input (Emily Hendershot)
            switch(direction) {
                case 'W':
                    if((maze[pacY-1][pacX] != '|') && (maze[pacY-1][pacX] != '-') && (pacY-1 >= 0)) {
                        pacY--; //move up 1
                    }
                    break;

                case 'S':
                    if((maze[pacY+1][pacX] != '|') && (maze[pacY+1][pacX] != '-') && (pacY+1 <= 29)) {
                        pacY++; //move down 1
                    }
                    break;

                case 'A':
                    if((maze[pacY][pacX-1] != '|') && (maze[pacY][pacX-1] != '-') && (pacX-1 >= 0)) {
                        pacX--; //move left 1
                    }
                    break;

                case 'D':
                    if((maze[pacY][pacX+1] != '|') && (maze[pacY][pacX+1] != '-') && (pacX+1 <= 29)) {
                        pacX++; //move right 1
                    }
                    break;
            }
            
            hundredthSecs = 0;  //hundredth-second counter is reset (Emily Hendershot)
            refresh();
        
        }
        
        //the loop pauses for 0.01 seconds before continuing, and updates the hundredth-seconds counter: (Emily Hendershot)
        napms(10);
        hundredthSecs++;
    }

    endwin();

    return 0;
}

//----------------------------------------------------
// PACMAN MOVEMENT & EATING DOTS
//----------------------------------------------------
void pacMoveEat(char maze[30][30], int key)
{
    char pacW, pacS, pacA, pacD; //pacW: UP, pacS: DOWN, pacA: LEFT, pacD: RIGHT

    //~~~~~MOVEMENT~~~~~
    //~ UP ~
    if((key == 'W' || key == 'w')) //as long as the space above is within the maze
    {
        direction = 'W';
    }

    //~ DOWN ~
    if((key == 'S' || key == 's')) //as long as the space below is within the maze
    {
        direction = 'S';
    }

    //~ LEFT ~
    if((key == 'A' || key == 'a')) //as long as the space to left is within the maze
    {
        direction = 'A';
    }

    //~ RIGHT ~
    if((key == 'D' || key == 'd')) //as long as the space to right is within the maze
    {
        direction = 'D';
    }

    //~~~~~EATING~~~~~
    if(maze[pacY][pacX] == '.') //if there's a dot at that coordinate then--
    {
        maze[pacY][pacX] = ' '; //replace with a blank space
    }
    
}

//----------------------------------------------------
// DRAWING THE MAZE (Emily Hendershot)
// Draws the maze borders (30x30 chars) and the
// maze's interior walls and Pac Dots.
// The current number of Pac Dots in the maze is also
// printed to the screen.
//----------------------------------------------------
void gameDraw() {
    //drawing the outer 30x30 borders
        mvhline(0,1,0,30);
        mvhline(31,1,0,30);
        mvvline(0,0,0,32);
        mvvline(0,31,0,32);

        dot_count = 0;
        
        for(int i=0; i<30; i++) {
            for(int j=0; j<30; j++) {
                move(j+1, i+1);
                printw("%c", maze[j][i]);
                if(maze[j][i] == '.') {
                    dot_count++;
                }
                if(maze[j][i] == '|') { //draw a vertical inner wall
                    mvvline(j+1,i+1,0,1);
                }
                if(maze[j][i] == '-') { //draw a horizontal inner wall
                    mvhline(j+1,i+1,0,1);
                }
            }
        }

        //printing total number of dots: (Emily Hendershot)
        move(33,0);
        printw("Pac Dots Remaining: %d", dot_count);
        refresh();
}

//----------------------------------------------------
// GHOST PLACEMENT (Emily Hendershot)
// Generates a random number between 0 and 29 for 
// x and y-coordinates for each ghost, then prints
// them to the screen.
//----------------------------------------------------
void ghostsPlace() {
    //randomly placing the 4 ghosts:
    srand((signed)time(NULL));
    ghost1_y = (rand() % 29 + 1);
    ghost1_x = (rand() % 29 + 1);
    while((maze[ghost1_y][ghost1_x] == '|') || (maze[ghost1_y][ghost1_x] == '-')) {
        ghost1_y = (rand() % 29 + 1);
        ghost1_x = (rand() % 29 + 1);
    }

    ghost2_y = (rand() % 29 + 1);
    ghost2_x = (rand() % 29 + 1);
    while((maze[ghost2_y][ghost2_x] == '|') || (maze[ghost2_y][ghost2_x] == '-')) {
        ghost2_y = (rand() % 29 + 1);
        ghost2_x = (rand() % 29 + 1);
    }

    ghost3_y = (rand() % 29 + 1);
    ghost3_x = (rand() % 29 + 1);
    while((maze[ghost3_y][ghost3_x] == '|') || (maze[ghost3_y][ghost3_x] == '-')) {
        ghost3_y = (rand() % 29 + 1);
        ghost3_x = (rand() % 29 + 1);
    }

    ghost4_y = (rand() % 29 + 1);
    ghost4_x = (rand() % 29 + 1);
    while((maze[ghost4_y][ghost4_x] == '|') || (maze[ghost4_y][ghost4_x] == '-')) {
        ghost4_y = (rand() % 29 + 1);
        ghost4_x = (rand() % 29 + 1);
    }
}

//----------------------------------------------------
// GHOST MOVEMENT (Emily Hendershot)
// Generates a random number between 1 and 4 for the
// direction that each ghost will move in, then
// checks if the new position is valid.
//----------------------------------------------------
void ghostMvt() {
    //changing and printing ghosts' current position (ghost movement):
            int new_ghost1_pos = (rand() % 4 + 1);
            if(new_ghost1_pos == 1) {
            new_ghost1_y = -1; //move up 1
            new_ghost1_x = 0;
            } else if(new_ghost1_pos == 2) {
                new_ghost1_y = 0; 
                new_ghost1_x = 1; //move right 1
            } else if(new_ghost1_pos == 3) {
                new_ghost1_y = 1; //move down 1
                new_ghost1_x = 0;
            } else  { //if new position = 4
                new_ghost1_y = 0;
                new_ghost1_x = -1; //move left 1
            }

            int new_ghost2_pos = (rand() % 4 + 1);
            if(new_ghost2_pos == 1) {
            new_ghost2_y = -1; //move up 1
            new_ghost2_x = 0;
            } else if(new_ghost2_pos == 2) {
                new_ghost2_y = 0; 
                new_ghost2_x = 1; //move right 1
            } else if(new_ghost2_pos == 3) {
                new_ghost2_y = 1; //move down 1
                new_ghost2_x = 0;
            } else  { //if new position = 4
                new_ghost2_y = 0;
                new_ghost2_x = -1; //move left 1
            }

            int new_ghost3_pos = (rand() % 4 + 1);
            if(new_ghost3_pos == 1) {
            new_ghost3_y = -1; //move up 1
            new_ghost3_x = 0;
            } else if(new_ghost3_pos == 2) {
                new_ghost3_y = 0; 
                new_ghost3_x = 1; //move right 1
            } else if(new_ghost3_pos == 3) {
                new_ghost3_y = 1; //move down 1
                new_ghost3_x = 0;
            } else  { //if new position = 4
                new_ghost3_y = 0;
                new_ghost3_x = -1; //move left 1
            }

            int new_ghost4_pos = (rand() % 4 + 1);
            if(new_ghost4_pos == 1) {
            new_ghost4_y = -1; //move up 1
            new_ghost4_x = 0;
            } else if(new_ghost4_pos == 2) {
                new_ghost4_y = 0; 
                new_ghost4_x = 1; //move right 1
            } else if(new_ghost4_pos == 3) {
                new_ghost4_y = 1; //move down 1
                new_ghost4_x = 0;
            } else  { //if new position = 4
                new_ghost4_y = 0;
                new_ghost4_x = -1; //move left 1
            }

            
            //check that new ghost positions won't be inside a wall, continue generating random numbers until ghost is in valid place:
            while((maze[ghost1_y + new_ghost1_y][ghost1_x + new_ghost1_x] == '|') || (maze[ghost1_y + new_ghost1_y][ghost1_x + new_ghost1_x] == '-') ||
                    ((ghost1_y + new_ghost1_y) < 0) || ((ghost1_y + new_ghost1_y) > 29) || ((ghost1_x + new_ghost1_x) < 0) || ((ghost1_x + new_ghost1_x) > 29)) {
                new_ghost1_pos = (rand() % 4 + 1);
            
                if(new_ghost1_pos == 1) {
                    new_ghost1_y = -1; //move up 1
                    new_ghost1_x = 0;
                } else if(new_ghost1_pos == 2) {
                    new_ghost1_y = 0; 
                    new_ghost1_x = 1; //move right 1
                } else if(new_ghost1_pos == 3) {
                    new_ghost1_y = -1; //move down 1
                    new_ghost1_x = 0;
                } else  { //if new position = 4
                    new_ghost1_y = 0;
                    new_ghost1_x = -1; //move left 1
                }
            }

            while((maze[ghost2_y + new_ghost2_y][ghost2_x + new_ghost2_x] == '|') || (maze[ghost2_y + new_ghost2_y][ghost2_x + new_ghost2_x] == '-') ||
                    ((ghost2_y + new_ghost2_y) < 0) || ((ghost2_y + new_ghost2_y) > 29) || ((ghost2_x + new_ghost2_x) < 0) || ((ghost2_x + new_ghost2_x) > 29)) {
                new_ghost2_pos = (rand() % 4 + 1);
            
                if(new_ghost2_pos == 1) {
                    new_ghost2_y = -1; //move up 1
                    new_ghost2_x = 0;
                } else if(new_ghost2_pos == 2) {
                    new_ghost2_y = 0; 
                    new_ghost2_x = 1; //move right 1
                } else if(new_ghost2_pos == 3) {
                    new_ghost2_y = -1; //move down 1
                    new_ghost2_x = 0;
                } else  { //if new position = 4
                    new_ghost2_y = 0;
                    new_ghost2_x = -1; //move left 1
                }
            }

            while((maze[ghost3_y + new_ghost3_y][ghost3_x + new_ghost3_x] == '|') || (maze[ghost3_y + new_ghost3_y][ghost3_x + new_ghost3_x] == '-') ||
                    ((ghost3_y + new_ghost3_y) < 0) || ((ghost3_y + new_ghost3_y) > 29) || ((ghost3_x + new_ghost3_x) < 0) || ((ghost3_x + new_ghost3_x) > 29)) {
                new_ghost3_pos = (rand() % 4 + 1);
            
                if(new_ghost3_pos == 1) {
                    new_ghost3_y = -1; //move up 1
                    new_ghost3_x = 0;
                } else if(new_ghost3_pos == 2) {
                    new_ghost3_y = 0; 
                    new_ghost3_x = 1; //move right 1
                } else if(new_ghost3_pos == 3) {
                    new_ghost3_y = -1; //move down 1
                    new_ghost3_x = 0;
                } else  { //if new position = 4
                    new_ghost3_y = 0;
                    new_ghost3_x = -1; //move left 1
                }
            }

            while((maze[ghost4_y + new_ghost4_y][ghost4_x + new_ghost4_x] == '|') || (maze[ghost4_y + new_ghost4_y][ghost4_x + new_ghost4_x] == '-') ||
                    ((ghost4_y + new_ghost4_y) < 0) || ((ghost4_y + new_ghost4_y) > 29) || ((ghost4_x + new_ghost4_x) < 0) || ((ghost4_x + new_ghost4_x) > 29)) {
                new_ghost4_pos = (rand() % 4 + 1);
            
                if(new_ghost4_pos == 1) {
                    new_ghost4_y = -1; //move up 1
                    new_ghost4_x = 0;
                } else if(new_ghost4_pos == 2) {
                    new_ghost4_y = 0; 
                    new_ghost4_x = 1; //move right 1
                } else if(new_ghost4_pos == 3) {
                    new_ghost4_y = -1; //move down 1
                    new_ghost4_x = 0;
                } else  { //if new position = 4
                    new_ghost4_y = 0;
                    new_ghost4_x = -1; //move left 1
                }
            }

            //update new ghost coordinates:
            ghost1_y += new_ghost1_y;
            ghost1_x += new_ghost1_x;

            ghost2_y += new_ghost2_y;
            ghost2_x += new_ghost2_x;

            ghost3_y += new_ghost3_y;
            ghost3_x += new_ghost3_x;

            ghost4_y += new_ghost4_y;
            ghost4_x += new_ghost4_x;
}