//----------------------------------------------------
// WHEN COMPILING: gcc name_of_file.c -lncurses
//----------------------------------------------------

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
//#include <stdbool.h> //commenting this out for now, looks like we may not need it

//Pacman starts at the top left corner (0, 0) (KAO)
int pacY = 0; //pacman at y=0 (KAO)
int pacX = 0; //pacman at x=0 (KAO)
char direction = 'S'; //pacman starts game moving down until player changes direction
int hundredthSecs = 0;

int power = 0; //powerup set to off by default (KAO)
struct timespec powerTime; //time limit for power pellet powerup (KAO)

//Track ghost status: 1-alive or 0-dead (KAO)
int g1State = 1; //set ghost state as alive: 1 (KAO)
int g2State = 1; //set ghost state as alive: 1 (KAO)
int g3State = 1; //set ghost state as alive: 1 (KAO)
int g4State = 1; //set ghost state as alive: 1 (KAO)

void pacMoveEat(char maze[30][30], int key); //function prototype (KAO)

int main() {
    initscr();

    curs_set(0); //set to 0 to hide cursor (KAO)

    int key;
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

    
    srand((signed)time(NULL));

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    //Power Pellet Generator - randomly add 4 power pellets to the maze-
    //each time a new game starts. The pellets give a 10 second powerup-
    //allowing Pacman to eat the ghosts and obtain immunity for that period
    //(KAO)
    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    int pellets = 0; //pellets that will be rand placed (KAO)

    while(pellets < 4) //limit to 4 pellets (KAO)
    {
        int pelletY = rand() % 30; //rand place for pellet at pos Y (KAO)
        int pelletX = rand() % 30; //rand place for pellet at pos X (KAO)

        if(maze[pelletY][pelletX] == ' ') //if that coordinate is empty then-- (KAO)
        {
            maze[pelletY][pelletX] = 'O'; //place pellet (KAO)
            pellets++; //a new pellet was added (KAO)
        }
    }
    
    //randomly placing the 4 ghosts:
    int ghost1_y = (rand() % 29 + 1);
    int ghost1_x = (rand() % 29 + 1);
    while((maze[ghost1_y][ghost1_x] == '|') || (maze[ghost1_y][ghost1_x] == '-')) {
        ghost1_y = (rand() % 29 + 1);
        ghost1_x = (rand() % 29 + 1);
    }

    int ghost2_y = (rand() % 29 + 1);
    int ghost2_x = (rand() % 29 + 1);
    while((maze[ghost2_y][ghost2_x] == '|') || (maze[ghost2_y][ghost2_x] == '-')) {
        ghost2_y = (rand() % 29 + 1);
        ghost2_x = (rand() % 29 + 1);
    }

    int ghost3_y = (rand() % 29 + 1);
    int ghost3_x = (rand() % 29 + 1);
    while((maze[ghost3_y][ghost3_x] == '|') || (maze[ghost3_y][ghost3_x] == '-')) {
        ghost3_y = (rand() % 29 + 1);
        ghost3_x = (rand() % 29 + 1);
    }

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

        //~~~~~PACMAN SPAWN~~~~~ (KAO)
        move(pacY + 1, pacX + 1); //start at top left corner (KAO)
        addch('P'); //PACMAN (KAO)
        refresh(); //apply changes
        key = getch(); //get user input char
        pacMoveEat(maze, key); //pass key to function (KAO)

        //~~~~~TIMER~~~~~ (KAO)
        if(power == 1) //if powerup ON (KAO)
        {
            struct timespec currentTime; //store current time (KAO)
            clock_gettime(CLOCK_MONOTONIC, &currentTime); //get real time (KAO)

            //check if 10 seconds passed (KAO)
            if(currentTime.tv_sec > powerTime.tv_sec || //if curr time is more than power time (10 secs) OR
            //curr time and powerup time is equal AND if so are curr nanosecs greater or equal than powerup limit of nanosecs (KAO)
            (currentTime.tv_sec == powerTime.tv_sec && currentTime.tv_nsec >= powerTime.tv_nsec))
            {
                power = 0; //powerup OFF (KAO)
            }
        }

        //ghosts spawn
        //ghost status check and transformation (KAO)
        //~ Ghost 1 ~
        if(g1State == 1) //if ghost is alive (1) (KAO)
        {
            move(ghost1_y + 1,ghost1_x + 1);

            if(power == 1) //if powerup ON then-- (KAO)
            {
                printw("X"); //ghost turns into an "X" and can be eaten (KAO)
            }

            else //if powerup OFF then-- (KAO)
            {
                printw("G"); //stay as default "G" (KAO)
            } 
        }
        
        //~ Ghost 2 ~
        if(g2State == 1) //if ghost is alive (1)
        {
            move(ghost2_y + 1,ghost2_x + 1);

            if(power == 1) //if powerup ON then-- (KAO)
            {
                printw("X"); //ghost turns into an "X" and can be eaten (KAO)
            }

            else //if powerup OFF then-- (KAO)
            {
                printw("G"); //stay as default "G" (KAO)
            }
        }

        //~ Ghost 3 ~
        if(g3State == 1) //if ghost is alive (1)
        {
            move(ghost3_y + 1,ghost3_x + 1);

            if(power == 1) //if powerup ON then-- (KAO)
            {
                printw("X"); //ghost turns into an "X" and can be eaten (KAO)
            }

            else //if powerup OFF then-- (KAO)
            {
                printw("G"); //stay as default "G" (KAO)
            }
        }

        //~ Ghost 4 ~
        if(g4State == 1) //if ghost is alive (1)
        {
            move(ghost4_y + 1,ghost4_x + 1);

            if(power == 1) //if powerup ON then-- (KAO)
            {
                printw("X"); //ghost turns into an "X" and can be eaten (KAO)
            }

            else //if powerup OFF then-- (KAO)
            {
                printw("G"); //stay as default "G" (KAO)
            }
        }
        refresh();
        
        if(hundredthSecs >= 50) {
            //Power pellet verification to determine if eating the ghost is allowed at time of collisiom (KAO)
            //GAME OVER (if a ghost hits Pacman) (KAO):
            if(g1State == 1 && (ghost1_x==pacX) && (ghost1_y == pacY)) //if ghost is alive (1) and at same position as PACMAN-- (KAO)
            {
                if(power == 1) //if powerup ON-- (KAO)
                {
                    g1State = 0; //ghost is eliminated (KAO)
                }
                else //otherwise if powerup is OFF (KAO)
                {
                    endwin();
                    return 0; //end game (KAO)
                }
            }

            if(g2State == 1 && (ghost2_x==pacX) && (ghost2_y == pacY)) //if ghost is alive (1) and at same position as PACMAN-- (KAO)
            {
                if(power == 1) //if powerup ON-- (KAO)
                {
                    g2State = 0; //ghost is eliminated (KAO)
                }
                else //otherwise if powerup is OFF (KAO)
                {
                    endwin();
                    return 0; //end game (KAO)
                }
            }

            if(g3State == 1 && (ghost3_x==pacX) && (ghost3_y == pacY)) //if ghost is alive (1) and at same position as PACMAN-- (KAO)
            {
                if(power == 1) //if powerup ON-- (KAO)
                {
                    g3State = 0; //ghost is eliminated (KAO)
                }
                else //otherwise if powerup is OFF (KAO)
                {
                    endwin();
                    return 0; //end game (KAO)
                }
            }

            if(g4State == 1 && (ghost4_x==pacX) && (ghost4_y == pacY)) //if ghost is alive (1) and at same position as PACMAN--
            {
                if(power == 1) //if powerup ON--(KAO)
                {
                    g4State = 0; //ghost is eliminated (KAO)
                }
                else //otherwise if powerup is OFF (KAO)
                {
                    endwin();
                    return 0; //end game (KAO)
                }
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

            //update new ghost coordinates IF ghost is alive (KAO):
            if(g1State == 1) //if ghost alive(1) then--(KAO)
            {   //update coordinates
                ghost1_y += new_ghost1_y;
                ghost1_x += new_ghost1_x;
            }
            
            if(g2State == 1) //if ghost alive(1) then-- (KAO)
            {   //update coordinates
                ghost2_y += new_ghost2_y;
                ghost2_x += new_ghost2_x;
            }

            if(g3State == 1) //if ghost alive(1) then-- (KAO)
            {   //update coordinates
                ghost3_y += new_ghost3_y;
                ghost3_x += new_ghost3_x;
            }

            if(g4State == 1) //if ghost alive(1) then-- (KAO)
            {   //update coordinates
                ghost4_y += new_ghost4_y;
                ghost4_x += new_ghost4_x;
            }
            
            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            //Pacman movement (KAO) originally made as if statements but chenged to switch (Emily Hendershot)
            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            switch(direction) {
                case 'W': //move UP (KAO)
                    //if not maze walls, decrement pacY to check above, while keeping the X position (KAO)
                    if((maze[pacY-1][pacX] != '|') && (maze[pacY-1][pacX] != '-') && (pacY-1 >= 0)) {
                        pacY--; //move up 1 (KAO)
                    }
                    break;

                case 'S': //mode DOWN (KAO)
                    //if not maze walls, increment pacY to check below, while keeping the X position (KAO)
                    if((maze[pacY+1][pacX] != '|') && (maze[pacY+1][pacX] != '-') && (pacY+1 <= 29)) {
                        pacY++; //move down 1 (KAO)
                    }
                    break;

                case 'A': //move LEFT (KAO)
                    //if not maze walls, decrement pacX to check left, while keeping the Y position (KAO)
                    if((maze[pacY][pacX-1] != '|') && (maze[pacY][pacX-1] != '-') && (pacX-1 >= 0)) {
                        pacX--; //move left 1 (KAO)
                    }
                    break;

                case 'D': //move RIGHT (KAO)
                    //if not maze walls, increment pacX to check right, while keeping the Y position (KAO)
                    if((maze[pacY][pacX+1] != '|') && (maze[pacY][pacX+1] != '-') && (pacX+1 <= 29)) {
                        pacX++; //move right 1 (KAO)
                    }
                    break;
            }
            
            hundredthSecs = 0;
            refresh();
        
        }
        
        napms(10);
        hundredthSecs++;
    }
    endwin();


    return 0;
}

//----------------------------------------------------
// PACMAN MOVEMENT & EATING - KAO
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
    //~ DOTS ~
    if(maze[pacY][pacX] == '.') //if there's a dot at that coordinate then--
    {
        maze[pacY][pacX] = ' '; //replace with a blank space
    }
    
    //~ POWER PELLETS ~
    if(maze[pacY][pacX] == 'O') //if there's a power pellet at that coordinate then--
    {
        maze[pacY][pacX] = ' '; //replace with a blank space

        power = 1; //powerup is ON
        clock_gettime(CLOCK_MONOTONIC, &powerTime); //get current time
        powerTime.tv_sec += 10; //set limit of 10 seconds from current time
    }
}