//----------------------------------------------------
// WHEN COMPILING: gcc name_of_file.c -lncurses
//----------------------------------------------------

// Key Functions:
// mvhline(y, x, ch, n) → Draws a horizontal line starting at (y, x) using character ch repeated n times.
// mvvline(y, x, ch, n) → Draws a vertical line starting at (y, x) using character ch repeated n times.
// mvprintw(y, x, "text") → Moves cursor and prints text.

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
//#include <stdbool.h> //commenting this out for now, looks like we may not need it

//Pacman starts at the top left corner (0, 0)
int pacY = 0; //pacman at y=0
int pacX = 0; //pacman at x=0
char direction = 'S'; //pacman starts game moving down until player changes direction
int hundredthSecs = 0;

void pacMoveEat(char maze[30][30], int key);//function prototype

int main() {
    initscr();

    int key;
    initscr();
    keypad(stdscr, TRUE); //Arguements: screen, enable/disable (DISABLED BY DEFAULT)
    noecho(); //disables "echoing" what's typed to the screen

    //the maze array:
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

    //randomly placing the 4 ghosts:
    srand((signed)time(NULL));
    int ghost1_y = (rand() % 29 + 1);
    int ghost1_x = (rand() % 29 + 1);
    while((maze[ghost1_y][ghost1_x] == '|') || (maze[ghost1_y][ghost1_x] == '-')) {
        ghost1_y = (rand() % 29 + 1);
        ghost1_x = (rand() % 29 + 1);
    }
    srand((signed)time(NULL));
    int ghost2_y = (rand() % 29 + 1);
    int ghost2_x = (rand() % 29 + 1);
    while((maze[ghost2_y][ghost2_x] == '|') || (maze[ghost2_y][ghost2_x] == '-')) {
        ghost2_y = (rand() % 29 + 1);
        ghost2_x = (rand() % 29 + 1);
    }
    srand((signed)time(NULL));
    int ghost3_y = (rand() % 29 + 1);
    int ghost3_x = (rand() % 29 + 1);
    while((maze[ghost3_y][ghost3_x] == '|') || (maze[ghost3_y][ghost3_x] == '-')) {
        ghost3_y = (rand() % 29 + 1);
        ghost3_x = (rand() % 29 + 1);
    }
    srand((signed)time(NULL));
    int ghost4_y = (rand() % 29 + 1);
    int ghost4_x = (rand() % 29 + 1);
    while((maze[ghost4_y][ghost4_x] == '|') || (maze[ghost4_y][ghost4_x] == '-')) {
        ghost4_y = (rand() % 29 + 1);
        ghost4_x = (rand() % 29 + 1);
    }

    while(1) {
        nodelay(stdscr, TRUE); //loop continues regardless of player input

        //drawing the outer 30x30 borders
        mvhline(0,1,0,30);
        mvhline(31,1,0,30);
        mvvline(0,0,0,32);
        mvvline(0,31,0,32);

        int dot_count = 0;
        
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

        //printing total number of dots for testing:
        move(33,0);
        printw("Pac Dots Remaining: %d", dot_count);
        refresh();

        //WIN (Pacman eats all the dots):
        if(dot_count == 0) {
            endwin();
            return 0;
        }

        //~~~~~PACMAN SPAWN~~~~~
        move(pacY + 1, pacX + 1); //start at top left corner
        addch('P'); //PACMAN
        refresh(); //apply changes
        key = getch();
        pacMoveEat(maze, key); //pass key to function~

        //ghosts spawn:
        move(ghost1_y + 1,ghost1_x + 1);
        printw("G");
        move(ghost2_y + 1,ghost2_x + 1);
        printw("G");
        move(ghost3_y + 1,ghost3_x + 1);
        printw("G");
        move(ghost4_y + 1,ghost4_x + 1);
        printw("G");
        refresh();
        
        if(hundredthSecs >= 50) {
            //GAME OVER (if a ghost hits Pacman):
            if(((ghost1_x==pacX) && (ghost1_y == pacY)) || ((ghost2_x==pacX) && (ghost2_y == pacY)) ||
                    ((ghost3_x==pacX) && (ghost3_y == pacY)) || ((ghost4_x==pacX) && (ghost4_y == pacY)))
            {
                endwin();
                return 0;
            }

            //changing and printing ghosts' current position (ghost movement):
            int new_ghost1_y, new_ghost1_x;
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

            int new_ghost2_y, new_ghost2_x;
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

            int new_ghost3_y, new_ghost3_x;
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

            int new_ghost4_y, new_ghost4_x;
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

            //clear();
            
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
            
            hundredthSecs = 0;
            refresh();
        
        }

        /* int x, y;
        x = y = 1;
        move(y,x); //moves cursor to upper-left entrance of maze */
        
        
        
        //refresh();
        
        napms(10);
        hundredthSecs++;
    }

        
    //}

    //refresh();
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
    if((key == 'W' || key == 'w') /* && pacY > 0 */) //as long as the space above is within the maze
    {
        /* pacW = maze[pacY - 1][pacX]; //decrement pacY to check above, while keeping the X position
        if(pacW != '|' && pacW != '-') //if not maze walls--
        {
            pacY--; //move up
        } */

        direction = 'W';
    }

    //~ DOWN ~
    if((key == 'S' || key == 's') /* && pacY < 29 */) //as long as the space below is within the maze
    {
        /* pacS = maze[pacY + 1][pacX]; //increment pacY to check below, while keeping the X position
        if(pacS != '|' && pacS != '-') //if not maze walls--
        {
            pacY++; //move down
        } */

        direction = 'S';
    }

    //~ LEFT ~
    if((key == 'A' || key == 'a') /* && pacX > 0*/ ) //as long as the space to left is within the maze
    {
        /* pacA = maze[pacY][pacX - 1]; //decrement pacX to check left, while keeping the Y position
        if(pacA != '|' && pacA != '-') //if not maze walls--
        {
            pacX--; //move left
        } */

        direction = 'A';
    }

    //~ RIGHT ~
    if((key == 'D' || key == 'd') /* && pacX < 29*/ ) //as long as the space to right is within the maze
    {
        /* pacD = maze[pacY][pacX + 1]; //increment pacX to check right, while keeping the Y position
        if(pacD != '|' && pacD != '-') //if not maze walls--
        {
            pacX++; //move right
        } */

        direction = 'D';
    }

    //~~~~~EATING~~~~~
    if(maze[pacY][pacX] == '.') //if there's a dot at that coordinate then--
    {
        maze[pacY][pacX] = ' '; //replace with a blank space
    }
    
}

