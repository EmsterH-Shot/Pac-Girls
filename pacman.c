//----------------------------------------------------
// WHEN COMPILING: gcc name_of_file.c -lncurses
//----------------------------------------------------

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

//Pacman starts at the top left corner (0, 0)
int pacY = 0; //pacman at y=0
int pacX = 0; //pacman at x=0

//declaring some global variables: (Emily Hendershot)
char pacDir = 'D'; //pacman starts game moving right until player changes direction or hits a wall
char ghost1Dir, ghost2Dir, ghost3Dir,ghost4Dir; //will be used to store each ghost's current direction they're moving in
int hundredthSecs = 0; //sets hundredth-second counter to 0
int dot_count; //number of Pac Dots
bool gameOver = FALSE; //set to FALSE until Pacman is hit by a ghost (see GAME OVER CHECK and GAME OVER SCREEN)

void pacMoveEat(char maze[30][30], int key);//function prototype

void ghostsPlace(); //function prototype (Emily Hendershot)

void gameDraw(); //function prototype (Emily Hendershot)

void ghostMvt(); //function prototype (Emily Hendershot)

void gameOverCheck(); //function prototype (Emily Hendershot)

void gameOverScreen(); //function prototype (Emily Hendershot)

void winningScreen(); //function prototype (Emily Hendershot)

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

    //setting up color: (Emily Hendershot)
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK); //maze is WHITE
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); //Pacman is YELLOW
    init_pair(3, COLOR_RED, COLOR_BLACK); // ghost1 is RED
    init_pair(4, COLOR_GREEN, COLOR_BLACK); //ghost2 is GREEN (no orange available for the classic color :( )
    init_pair(5, COLOR_CYAN, COLOR_BLACK); // ghost3 is CYAN
    init_pair(6, COLOR_MAGENTA, COLOR_BLACK); //ghost4 is MAGENTA (closest color to pink for the classic color (: )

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
        attron(COLOR_PAIR(2)); //Pacman's color is set to YELLOW (Emily Hendershot)
        addch('P'); //PACMAN
        attroff(COLOR_PAIR(2));
        refresh(); //apply changes
        key = getch();
        pacMoveEat(maze, key); //pass key to function~

        //ghosts spawn: (Emily Hendershot)
        move(ghost1_y + 1,ghost1_x + 1);
        attron(COLOR_PAIR(3));
        printw("G");
        attroff(COLOR_PAIR(3));

        move(ghost2_y + 1,ghost2_x + 1);
        attron(COLOR_PAIR(4));
        printw("G");
        attroff(COLOR_PAIR(4));

        move(ghost3_y + 1,ghost3_x + 1);
        attron(COLOR_PAIR(5));
        printw("G");
        attroff(COLOR_PAIR(5));

        move(ghost4_y + 1,ghost4_x + 1);
        attron(COLOR_PAIR(6));
        printw("G");
        attroff(COLOR_PAIR(6));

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
            // Calls the gameOverCheck function to see if Pacman
            // has collided with a ghost.
            // This is done BEFORE the WINNING check, because if
            // Pacman collides with a ghost while getting the
            // last Pac Dot, that still counts as getting hit by
            // a ghost!
            //----------------------------------------------------
            gameOverCheck(); 
            if(gameOver == TRUE) {
                return 0; //end game
            }

            //----------------------------------------------------
            // WINNING CHECK: (Emily Hendershot)
            // Checks if the number of Pac Dots remaining is
            // zero. If so, the game ends with a WINNING message.
            //----------------------------------------------------
            if(dot_count == 149) {
                winningScreen();
            }
            if(gameOver == TRUE) {
                return 0; //end game
            }

            //moves player in new direction based on input (Emily Hendershot)
            switch(pacDir) {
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

            ghostMvt(); //ghosts move (Emily Hendershot)
            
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
        pacDir = 'W';
    }

    //~ DOWN ~
    if((key == 'S' || key == 's')) //as long as the space below is within the maze
    {
        pacDir = 'S';
    }

    //~ LEFT ~
    if((key == 'A' || key == 'a')) //as long as the space to left is within the maze
    {
        pacDir = 'A';
    }

    //~ RIGHT ~
    if((key == 'D' || key == 'd')) //as long as the space to right is within the maze
    {
        pacDir = 'D';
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
// The current number of Pac Dots in the maze and 
// basic instructions are also printed to the screen.
//----------------------------------------------------
void gameDraw() {
    attron(COLOR_PAIR(1)); //sets up B/W color scheme: maze itself is WHITE against a BLACK background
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

        //printing basic playing instructions: (Emily Hendershot)
        move(33,0);
        printw("Use WASD to change direction/move, Ctl+C to quit.");
        move(34,0);
        printw("Avoid the ghosts.");
        move(35,0);
        printw("Eat all the dots to WIN!");
        refresh();

        //printing total number of dots and a box around the message: (Emily Hendershot)
        mvhline(36,0,0,25);
        mvhline(38,0,0,25);
        mvvline(37,0,0,1);
        mvvline(37,24,0,1);
        move(37,1);
        printw("Pac Dots Remaining: %d", dot_count);

        attroff(COLOR_PAIR(1));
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
                ghost1Dir = 'W';
            } else if(new_ghost1_pos == 2) {
                new_ghost1_y = 0; 
                new_ghost1_x = 1; //move right 1
                ghost1Dir = 'D';
            } else if(new_ghost1_pos == 3) {
                new_ghost1_y = 1; //move down 1
                new_ghost1_x = 0;
                ghost1Dir = 'S';
            } else  { //if new position = 4
                new_ghost1_y = 0;
                new_ghost1_x = -1; //move left 1
                ghost1Dir = 'A';
            }

            int new_ghost2_pos = (rand() % 4 + 1);
            if(new_ghost2_pos == 1) {
                new_ghost2_y = -1; //move up 1
                new_ghost2_x = 0;
                ghost2Dir = 'W';
            } else if(new_ghost2_pos == 2) {
                new_ghost2_y = 0; 
                new_ghost2_x = 1; //move right 1
                ghost2Dir = 'D';
            } else if(new_ghost2_pos == 3) {
                new_ghost2_y = 1; //move down 1
                new_ghost2_x = 0;
                ghost3Dir = 'S';
            } else  { //if new position = 4
                new_ghost2_y = 0;
                new_ghost2_x = -1; //move left 1
                ghost2Dir = 'A';
            }

            int new_ghost3_pos = (rand() % 4 + 1);
            if(new_ghost3_pos == 1) {
                new_ghost3_y = -1; //move up 1
                new_ghost3_x = 0;
                ghost3Dir = 'W';
            } else if(new_ghost3_pos == 2) {
                new_ghost3_y = 0; 
                new_ghost3_x = 1; //move right 1
                ghost3Dir = 'D';
            } else if(new_ghost3_pos == 3) {
                new_ghost3_y = 1; //move down 1
                new_ghost3_x = 0;
                ghost3Dir = 'S';
            } else  { //if new position = 4
                new_ghost3_y = 0;
                new_ghost3_x = -1; //move left 1
                ghost3Dir = 'A';
            }

            int new_ghost4_pos = (rand() % 4 + 1);
            if(new_ghost4_pos == 1) {
                new_ghost4_y = -1; //move up 1
                new_ghost4_x = 0;
                ghost4Dir = 'W';
            } else if(new_ghost4_pos == 2) {
                new_ghost4_y = 0; 
                new_ghost4_x = 1; //move right 1
                ghost4Dir = 'D';
            } else if(new_ghost4_pos == 3) {
                new_ghost4_y = 1; //move down 1
                new_ghost4_x = 0;
                ghost4Dir = 'S';
            } else  { //if new position = 4
                new_ghost4_y = 0;
                new_ghost4_x = -1; //move left 1
                ghost4Dir = 'A';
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

//----------------------------------------------------
// GAME OVER CHECK: (Emily Hendershot)
// Checks if a ghost is in the same position as
// Pacman, OR if if a ghost is in the same position 
// as Pacman just was AND they are moving in OPPOSITE 
// directions. If so, the game ends with a GAME OVER
// message by calling the gameOverScreen function.
//----------------------------------------------------
void gameOverCheck() {
    //First, check if Pacman and a ghost enter the EXACT SAME POSITION at the EXACT SAME TIME:
    if(((ghost1_x==pacX) && (ghost1_y == pacY)) || ((ghost2_x==pacX) && (ghost2_y == pacY)) ||
            ((ghost3_x==pacX) && (ghost3_y == pacY)) || ((ghost4_x==pacX) && (ghost4_y == pacY)))
    {
        gameOverScreen();
    }

    //Then, check if they are "swapping places", meaning they run into each other FROM ADJACENT SPACES: 
    else {
        switch(pacDir) {
            case 'W':
                if(ghost1Dir == 'S') {
                    if((pacY == (ghost1_y+1)) && (pacX == ghost1_x)) {
                        gameOverScreen();
                    }
                    
                } if(ghost2Dir == 'S') {
                    if((pacY == (ghost2_y+1)) && (pacX == ghost2_x)) {
                        gameOverScreen();
                    
                } if(ghost3Dir == 'S') {
                    if((pacY == (ghost3_y+1)) && (pacX == ghost3_x)) {
                        gameOverScreen();
                    }
                    
                } if(ghost4Dir == 'S') {
                    if((pacY == (ghost4_y+1)) && (pacX == ghost4_x)) {
                        gameOverScreen();
                    }
                    
                }
                break;

            case 'S':
                if(ghost1Dir == 'W') {
                    if((pacY == (ghost1_y-1)) && (pacX == ghost1_x)) {
                        gameOverScreen();
                    }
                } if(ghost2Dir == 'W') {
                    if((pacY == (ghost2_y-1)) && (pacX == ghost2_x)) {
                        gameOverScreen();
                    }
                } if(ghost3Dir == 'W') {
                    if((pacY == (ghost3_y-1)) && (pacX == ghost3_x)) {
                        gameOverScreen();
                    }
                } if(ghost4Dir == 'W') {
                    if((pacY == (ghost4_y-1)) && (pacX == ghost4_x)) {
                        gameOverScreen();
                    }
                }
                break;

            case 'A':
                if(ghost1Dir == 'D') {
                    if((pacX == (ghost1_x-1)) && (pacY == ghost1_y)) {
                        gameOverScreen();
                    }
                } if(ghost2Dir == 'D') {
                    if((pacX == (ghost2_x-1)) && (pacY == ghost2_y)) {
                        gameOverScreen();
                    }
                } if(ghost3Dir == 'D') {
                    if((pacX == (ghost3_x-1)) && (pacY == ghost3_y)) {
                        gameOverScreen();
                    }
                } if(ghost4Dir == 'D') {
                    if((pacX == (ghost4_x-1)) && (pacY == ghost4_y)) {
                        gameOverScreen();
                    }
                }
                break;

            case 'D':
                if(ghost1Dir == 'A') {
                    if((pacX == (ghost1_x+1)) && (pacY == ghost1_y)) {
                        gameOverScreen();
                    }
                    
                } if(ghost2Dir == 'A') {
                    if((pacX == (ghost2_x+1)) && (pacY == ghost2_y)) {
                        gameOverScreen();
                    }
                    
                } if(ghost3Dir == 'A') {
                    if((pacX == (ghost3_x+1)) && (pacY == ghost3_y)) {
                        gameOverScreen();
                    }
                    
                } if(ghost4Dir == 'A') {
                    if((pacX == (ghost4_x+1)) && (pacY == ghost4_y)) {
                        gameOverScreen();
                    }
                    
                }
                break;
            }
        }
    }
}

//----------------------------------------------------
// GAME OVER SCREEN: (Emily Hendershot)
// If the gameOverCheck function calls this function,
// the GAME OVER screen is printed and the player is
// prompted to press any key, which sets gameOver
// to TRUE, prompting the program to end.
//----------------------------------------------------
void gameOverScreen() {
    nodelay(stdscr, FALSE);
    clear();
    move(15,15);
    attron(COLOR_PAIR(3)); 
    printw("GAME OVER");
    attroff(COLOR_PAIR(3));
    move(20,15);
    attron(COLOR_PAIR(1)); 
    printw("Press ANY KEY to QUIT");
    attroff(COLOR_PAIR(1));
    refresh();
    getch();
    endwin();
    gameOver = TRUE;
}

//----------------------------------------------------
// WINNING SCREEN: (Emily Hendershot)
// If the player has eaten all the Pac Dots without
// hitting a ghost, the WINNING screen is printed and
// the player is prompted to press any key, which
// sets gameOver to TRUE, prompting the program to
// end.
//----------------------------------------------------
void winningScreen() {
    nodelay(stdscr, FALSE);
    clear();
    move(15,15);
    attron(COLOR_PAIR(2)); 
    printw("CONGRATS, YOU WON!");
    attroff(COLOR_PAIR(2));
    move(20,15);
    attron(COLOR_PAIR(1)); 
    printw("Press ANY KEY to QUIT");
    attroff(COLOR_PAIR(1));
    refresh();
    getch();
    endwin();
    gameOver = TRUE;
}
