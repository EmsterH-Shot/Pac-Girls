//----------------------------------------------------
// WHEN COMPILING: gcc name_of_file.c -lncurses
//----------------------------------------------------

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

//Pacman starts at the top left corner (0, 0) (KAO)
int pacY = 0; //pacman at y=0 (KAO)
int pacX = 0; //pacman at x=0 (KAO)

//Pacman2 starts at the top left corner (0, 0) (KAO)
int pac2Y = 29; //pacman2 at y=29 (KAO)
int pac2X = 29; //pacman2 at x=29 (KAO)

//declaring some global variables: (EH)
char pacDir = 'D'; //pacman starts game moving right until player changes direction or hits a wall
char ghost1Dir, ghost2Dir, ghost3Dir,ghost4Dir; //will be used to store each ghost's current direction they're moving in
int hundredthSecs = 0; //sets hundredth-second counter to 0
int dot_count; //number of Pac Dots
bool gameOver = FALSE; //set to FALSE until Pacman is hit by a ghost (see GAME OVER CHECK and GAME OVER SCREEN)

char pac2Dir = 'A'; //Pacman2 starts game moving to the left (KAO)
bool isCoop = FALSE; //false: single player, true: co-op (KAO)

int power = 0; //powerup set to off by default (KAO)
struct timespec powerTime; //time limit for power pellet powerup (KAO)

//Track ghost status: 1-alive or 0-dead (KAO)
int g1State = 1; //set ghost state as alive: 1
int g2State = 1; //set ghost state as alive: 1
int g3State = 1; //set ghost state as alive: 1
int g4State = 1; //set ghost state as alive: 1

int introScreen(); //function prototype (KAO)

void pacMoveEat(char maze[30][30], int key);//function prototype (KAO)

void pac2MoveEat(char maze[30][30], int key);//function prototype (KAO)

void ghostsPlace(); //function prototype (EH)

void gameDraw(); //function prototype (EH)

void ghostMvt(); //function prototype (EH)

void gameOverCheck(); //function prototype (EH)

void gameOverScreen(); //function prototype (EH)

void winningScreen(); //function prototype (EH)

//the maze array: (EH)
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

//declaring global ghost coordinate variables: (EH)
int ghost1_x, ghost1_y, ghost2_x, ghost2_y, ghost3_x, ghost3_y, ghost4_x, ghost4_y;
int new_ghost1_x, new_ghost1_y, new_ghost2_x, new_ghost2_y, new_ghost3_x, new_ghost3_y, new_ghost4_x, new_ghost4_y;

int main() {
    //standard ncurses setup: (EH)
    initscr();

    //setting up color: (EH)
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK); //maze is WHITE
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); //Pacman is YELLOW
    init_pair(3, COLOR_RED, COLOR_BLACK); // ghost1 is RED
    init_pair(4, COLOR_GREEN, COLOR_BLACK); //ghost2 is GREEN
    init_pair(5, COLOR_CYAN, COLOR_BLACK); // ghost3 is CYAN
    init_pair(6, COLOR_MAGENTA, COLOR_BLACK); //Pacman2 is MAGENTA
    init_pair(7, COLOR_BLUE, COLOR_BLACK); //ghost4 is BLUE

    int key;
    keypad(stdscr, TRUE); //enables keyboard input
    noecho(); //disables "echoing" what's typed to the screen

    curs_set(0); //set to 0 to hide cursor (KAO)

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    //Welcome screen choices - (KAO)
    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    while(1)
    {
        int menuChoice = introScreen();

        switch(menuChoice)  
        {
            //~START GAME~
            case '1':
            isCoop = FALSE;
            clear();
            ghostsPlace(); //ghosts are placed (EH)
            break;
            
            //~START CO-OP~
            case '2':
            isCoop = TRUE;
            clear();
            ghostsPlace(); //ghosts are placed (EH)
            break;

            //~QUIT PROGRAM~
            case '3':
            endwin();
            return 0;

            default:
            break;
        }

        if(menuChoice == '1' || menuChoice == '2')
        {
            break; //exit menu loop, start game
        }
    }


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

    //----------------------------------------------------
    // MAIN GAME LOOP (while loop by EH)
    // In order to have a good response time between
    // player input and visual changes in the game, 
    // getch() is called every 0.01 seconds.
    //----------------------------------------------------
    while(1) {
        nodelay(stdscr, TRUE); //loop continues regardless of player input (EH)

        gameDraw(); //draws maze in its current state (EH)

        //~~~~~~~~~~~~~~~~~~~~~
        //  PACMAN SPAWN (KAO)
        //~~~~~~~~~~~~~~~~~~~~~~
        attron(COLOR_PAIR(2)); //Pacman's color is set to YELLOW (EH)
        move(pacY + 1, pacX + 1); //start at top left corner
        addch('P'); //PACMAN
        attroff(COLOR_PAIR(2));
        
        //~~~~~~~~~~~~~~~~~~~~~
        //  PACMAN2 SPAWN (KAO)
        //~~~~~~~~~~~~~~~~~~~~~~
        if(isCoop == TRUE)
        {
            attron(COLOR_PAIR(6));
            move(pac2Y + 1, pac2X + 1); //start at top left corner
            addch('N'); //PACMAN2
            attroff(COLOR_PAIR(6));
        }
        refresh(); //apply changes
        
        //~~~~~INPUT~~~~~
        key = getch();
        pacMoveEat(maze, key); //passes input from player 1 for movement inside maze

        if(isCoop == TRUE)
        {
            pac2MoveEat(maze, key); //passes input from player 2 for movement inside maze
        }

        //~~~~~~~~~~~~~~~~~~~~~
        //  POWER TIMER (KAO)
        //~~~~~~~~~~~~~~~~~~~~~~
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

        //ghosts spawn, and are colored based on current state (EH)
        //ghost status check and transformation (KAO)
        //~ Ghost 1 ~
        if(g1State == 1) //if ghost is alive (1) (KAO)
        {
            move(ghost1_y + 1,ghost1_x + 1);

            if(power == 1) //if powerup ON then-- (KAO)
            {
                attron(COLOR_PAIR(3));
                printw("X"); //ghost turns into an "X" and can be eaten (KAO)
                attroff(COLOR_PAIR(3));
            }

            else //if powerup OFF then-- (KAO)
            {
                attron(COLOR_PAIR(3));
                printw("G"); //stay as default "G" (KAO)
                attroff(COLOR_PAIR(3));
            } 
        }
        
        //~ Ghost 2 ~
        if(g2State == 1) //if ghost is alive (1)
        {
            move(ghost2_y + 1,ghost2_x + 1);

            if(power == 1) //if powerup ON then-- (KAO)
            {
                attron(COLOR_PAIR(4));
                printw("X"); //ghost turns into an "X" and can be eaten (KAO)
                attroff(COLOR_PAIR(4));
            }

            else //if powerup OFF then-- (KAO)
            {
                attron(COLOR_PAIR(4));
                printw("G"); //stay as default "G" (KAO)
                attroff(COLOR_PAIR(4));
            }
        }

        //~ Ghost 3 ~
        if(g3State == 1) //if ghost is alive (1)
        {
            move(ghost3_y + 1,ghost3_x + 1);

            if(power == 1) //if powerup ON then-- (KAO)
            {
                attron(COLOR_PAIR(5));
                printw("X"); //ghost turns into an "X" and can be eaten (KAO)
                attroff(COLOR_PAIR(5));
            }

            else //if powerup OFF then-- (KAO)
            {
                attron(COLOR_PAIR(5));
                printw("G"); //stay as default "G" (KAO)
                attroff(COLOR_PAIR(5));
            }
        }

        //~ Ghost 4 ~
        if(g4State == 1) //if ghost is alive (1)
        {
            move(ghost4_y + 1,ghost4_x + 1);

            if(power == 1) //if powerup ON then-- (KAO)
            {
                attron(COLOR_PAIR(7));
                printw("X"); //ghost turns into an "X" and can be eaten (KAO)
                attroff(COLOR_PAIR(7));
            }

            else //if powerup OFF then-- (KAO)
            {
                attron(COLOR_PAIR(7));
                printw("G"); //stay as default "G" (KAO)
                attroff(COLOR_PAIR(7));
            }
        }
        refresh();
        

        //----------------------------------------------------
        // VISUAL UPDATE (EH)
        // Three tenths of a second, the positions of Pacman
        // and the ghosts and the number of Pac Dots 
        // remaining are updated for the player to see.
        //----------------------------------------------------
        if(hundredthSecs >= 30) {
            //----------------------------------------------------
            // GAME OVER CHECK: (EH)
            // Calls the gameOverCheck function to see if Pacman
            // has collided with a ghost.
            // This is done BEFORE the WINNING check, because if
            // Pacman collides with a ghost while getting the
            // last Pac Dot, that still counts as getting hit by
            // a ghost!
            //----------------------------------------------------
            gameOverCheck(); 
            if(gameOver == TRUE) {
                endwin();
                return 0; //end game
            }

            //----------------------------------------------------
            // WINNING CHECK: (EH)
            // Checks if the number of Pac Dots remaining is
            // zero. If so, the game ends with a WINNING message.
            //----------------------------------------------------
            if(dot_count == 0) {
                winningScreen();
            }
            if(gameOver == TRUE) {
                return 0; //end game
            }

            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            //Pacman movement (KAO) originally made as if statements but chenged to switch (EH)
            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            switch(pacDir)
            {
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

            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            //Pacman movement (KAO)
            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if(isCoop == TRUE)
            {
                switch(pac2Dir)
                {
                    case 'W': //move UP (KAO)
                        //if not maze walls, decrement pacY to check above, while keeping the X position (KAO)
                        if((maze[pac2Y-1][pac2X] != '|') && (maze[pac2Y-1][pac2X] != '-') && (pac2Y-1 >= 0)) {
                            pac2Y--; //move up 1 (KAO)
                        }
                        break;

                    case 'S': //mode DOWN (KAO)
                        //if not maze walls, increment pacY to check below, while keeping the X position (KAO)
                        if((maze[pac2Y+1][pac2X] != '|') && (maze[pac2Y+1][pac2X] != '-') && (pac2Y+1 <= 29)) {
                            pac2Y++; //move down 1 (KAO)
                        }
                        break;

                    case 'A': //move LEFT (KAO)
                        //if not maze walls, decrement pacX to check left, while keeping the Y position (KAO)
                        if((maze[pac2Y][pac2X-1] != '|') && (maze[pac2Y][pac2X-1] != '-') && (pac2X-1 >= 0)) {
                            pac2X--; //move left 1 (KAO)
                        }
                        break;

                    case 'D': //move RIGHT (KAO)
                        //if not maze walls, increment pacX to check right, while keeping the Y position (KAO)
                        if((maze[pac2Y][pac2X+1] != '|') && (maze[pac2Y][pac2X+1] != '-') && (pac2X+1 <= 29)) {
                            pac2X++; //move right 1 (KAO)
                        }
                        break;
                }
            }

            gameOverCheck();

            //check collision before ghost movement (KAO)
            if(gameOver == TRUE)
            {
                endwin();
                return 0;
            }

            ghostMvt(); //ghosts move (EH)
            
            hundredthSecs = 0;  //hundredth-second counter is reset (EH)
            refresh();
        
        }
        
        //the loop pauses for 0.01 seconds before continuing, and updates the hundredth-seconds counter: (EH)
        napms(10);
        hundredthSecs++;
    }

    endwin();

    return 0;
}

//----------------------------------------------------
// WELCOME SCREEN WITH MENU OPTIONS- KAO
//----------------------------------------------------
int introScreen()
{
    int menuChoice;

    nodelay(stdscr, FALSE);
    clear();

    attron(COLOR_PAIR(5));
    move(10, 27);
    printw("~----------");
    attron(COLOR_PAIR(2));
    printw("<^>");
    attron(COLOR_PAIR(5));
    printw("----------~");
    //PACMAN title with color
    move(13, 29);
    attron(COLOR_PAIR(2));
    printw("P   ");

    attron(COLOR_PAIR(6));
    printw("A   ");

    attron(COLOR_PAIR(2));
    printw("C   ");

    attron(COLOR_PAIR(6));
    printw("M   ");

    attron(COLOR_PAIR(2));
    printw("A   ");

    attron(COLOR_PAIR(6));
    printw("N");

    attron(COLOR_PAIR(5));
    move(15, 27);
    printw("~----------<^>----------~");

    attron(COLOR_PAIR(2));
    move(15, 31);
    printw("~   GAME MENU   ~");

    attron(COLOR_PAIR(4));
    move(17, 29);
    printw("[1]   -   Start Game");

    attron(COLOR_PAIR(2));
    move(18, 29);
    printw("[2]   -   Co-Op");

    attron(COLOR_PAIR(3));
    move(19, 29);
    printw("[3]   -   Quit");

    attrset(A_NORMAL); //maze will be default color

    refresh();

    while(1)
    {
        menuChoice = getch();

        if(menuChoice >= '1' && menuChoice <= '3') //if choice within options
        {
            break;
        }
    }
    return menuChoice;
}

//----------------------------------------------------
// PACMAN MOVEMENT & EATING DOTS  - KAO
//----------------------------------------------------
void pacMoveEat(char maze[30][30], int key)
{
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

//----------------------------------------------------
// PACMAN2 MOVEMENT & EATING DOTS (for co-op)  - KAO
//----------------------------------------------------
void pac2MoveEat(char maze[30][30], int key)
{
    //~~~~~MOVEMENT~~~~~
    //~ UP ~
    if((key == KEY_UP)) //as long as the space above is within the maze
    {
        pac2Dir = 'W';
    }

    //~ DOWN ~
    if((key == KEY_DOWN)) //as long as the space below is within the maze
    {
        pac2Dir = 'S';
    }

    //~ LEFT ~
    if((key == KEY_LEFT)) //as long as the space to left is within the maze
    {
        pac2Dir = 'A';
    }

    //~ RIGHT ~
    if((key == KEY_RIGHT)) //as long as the space to right is within the maze
    {
        pac2Dir = 'D';
    }

    //~~~~~EATING~~~~~
    //~ DOTS ~
    if(maze[pac2Y][pac2X] == '.') //if there's a dot at that coordinate then--
    {
        maze[pac2Y][pac2X] = ' '; //replace with a blank space
    }
    
    //~ POWER PELLETS ~
    if(maze[pac2Y][pac2X] == 'O') //if there's a power pellet at that coordinate then--
    {
        maze[pac2Y][pac2X] = ' '; //replace with a blank space

        power = 1; //powerup is ON
        clock_gettime(CLOCK_MONOTONIC, &powerTime); //get current time
        powerTime.tv_sec += 10; //set limit of 10 seconds from current time
    }
}

//----------------------------------------------------
// DRAWING THE MAZE (EH)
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

        //printing basic playing instructions: (EH)
        move(33,0);
        printw("Use WASD to change direction/move.");
        move(34,0);
        printw("Avoid the ghosts.");
        move(35,0);
        printw("Eat all the dots to WIN!");
        refresh();

        //printing total number of dots and a box around the message: (EH)
        mvhline(36,0,0,25);
        mvhline(38,0,0,25);
        mvvline(37,0,0,1);
        mvvline(37,24,0,1);
        move(37,1);
        clrtoeol(); //clear leftover text from prev score (KAO)
        printw("Pac Dots Remaining: %d", dot_count);
        refresh();

        attroff(COLOR_PAIR(1));
}

//----------------------------------------------------
// GHOST PLACEMENT (EH)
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
// GHOST MOVEMENT: (Primarily by EH, with ghost
// state checks added by KAO)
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
                ghost2Dir = 'S';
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
                    new_ghost1_y = 1; //move down 1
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
                    new_ghost2_y = 1; //move down 1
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
                    new_ghost3_y = 1; //move down 1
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
                    new_ghost4_y = 1; //move down 1
                    new_ghost4_x = 0;
                } else  { //if new position = 4
                    new_ghost4_y = 0;
                    new_ghost4_x = -1; //move left 1
                }
            }

            //update new ghost coordinates:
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
}

//----------------------------------------------------
// GAME OVER CHECK: (Primarily by EH, with ghost
// state checks added by KAO)
// Checks if a ghost is in the same position as
// Pacman, OR if if a ghost is in the same position 
// as Pacman just was AND they are moving in OPPOSITE 
// directions. If so, the game ends with a GAME OVER
// message by calling the gameOverScreen function.
//----------------------------------------------------
void gameOverCheck() {
    //First, check if Pacman and a ghost enter the EXACT SAME POSITION at the EXACT SAME TIME:
    //Power pellet verification to determine if eating the ghost is allowed at time of collision (KAO)
    if(g1State == 1 && //if ghost is alive (1)-- (KAO)
      ((ghost1_x== pacX && ghost1_y == pacY) || //AND at same position as pac1-- (KAO)
       (isCoop == TRUE && ghost1_x == pac2X && ghost1_y == pac2Y))) //OR at pac2 position (KAO)
      {
        if(power == 1) //if powerup ON-- (KAO)
        {
            g1State = 0; //ghost is eliminated (KAO)
        }
        else //otherwise if powerup is OFF (KAO)
        {
            gameOverScreen();
            return;
        }
    }

    if(g2State == 1 && //if ghost is alive (1)-- (KAO)
      ((ghost2_x== pacX && ghost2_y == pacY) || //AND at same position as pac1-- (KAO)
       (isCoop == TRUE && ghost2_x == pac2X && ghost2_y == pac2Y))) //OR at pac2 position (KAO)
    {
        if(power == 1) //if powerup ON-- (KAO)
        {
            g2State = 0; //ghost is eliminated (KAO)
        }
        else //otherwise if powerup is OFF (KAO)
        {
            gameOverScreen();
            return;
        }
    }

    if(g3State == 1 && //if ghost is alive (1)-- (KAO)
      ((ghost3_x== pacX && ghost3_y == pacY) || //AND at same position as pac1-- (KAO)
       (isCoop == TRUE && ghost3_x == pac2X && ghost3_y == pac2Y))) //OR at pac2 position (KAO)
    {
        if(power == 1) //if powerup ON-- (KAO)
        {
            g3State = 0; //ghost is eliminated (KAO)
        }
        else //otherwise if powerup is OFF (KAO)
        {
            gameOverScreen();
            return;
        }
    }

    if(g4State == 1 && //if ghost is alive (1)-- (KAO)
      ((ghost4_x== pacX && ghost4_y == pacY) || //AND at same position as pac1-- (KAO)
       (isCoop == TRUE && ghost4_x == pac2X && ghost4_y == pac2Y))) //OR at pac2 position (KAO)
    {
        if(power == 1) //if powerup ON--(KAO)
        {
            g4State = 0; //ghost is eliminated (KAO)
        }
        else //otherwise if powerup is OFF (KAO)
        {
            gameOverScreen();
            return;
        }
    }

    //Then, check if they are "swapping places", meaning they run into each other FROM ADJACENT SPACES: 
    switch(pacDir) {
        //check if ghost is alive with g#State == 1 (KAO)
        case 'W':
            if(g1State == 1 && ghost1Dir == 'S') {
                if((pacY == (ghost1_y+1)) && (pacX == ghost1_x))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g1State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
                
            } if(g2State == 1 && ghost2Dir == 'S') {
                if((pacY == (ghost2_y+1)) && (pacX == ghost2_x))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g2State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
                
            } if(g3State == 1 &&ghost3Dir == 'S') {
                if((pacY == (ghost3_y+1)) && (pacX == ghost3_x))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g3State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
                
            } if(g4State == 1 &&ghost4Dir == 'S') {
                if((pacY == (ghost4_y+1)) && (pacX == ghost4_x))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g4State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
                
            }
            break;

        case 'S':
            if(g1State == 1 && ghost1Dir == 'W') {
                if((pacY == (ghost1_y-1)) && (pacX == ghost1_x))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g1State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }

            } if(g2State == 1 && ghost2Dir == 'W') {
                if((pacY == (ghost2_y-1)) && (pacX == ghost2_x))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g2State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }

            } if(g3State == 1 &&ghost3Dir == 'W') {
                if((pacY == (ghost3_y-1)) && (pacX == ghost3_x))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g3State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }

            } if(g4State == 1 && ghost4Dir == 'W') {
                if((pacY == (ghost4_y-1)) && (pacX == ghost4_x))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g4State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
            }

            break;

        case 'A':
            if(g1State == 1 && ghost1Dir == 'D') {
                if((pacX == (ghost1_x-1)) && (pacY == ghost1_y))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g1State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }

            } if(g2State == 1 && ghost2Dir == 'D') {
                if((pacX == (ghost2_x-1)) && (pacY == ghost2_y))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g2State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }

            } if(g3State == 1 && ghost3Dir == 'D') {
                if((pacX == (ghost3_x-1)) && (pacY == ghost3_y))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g3State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }

            } if(g4State == 1 && ghost4Dir == 'D') {
                if((pacX == (ghost4_x-1)) && (pacY == ghost4_y))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g4State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
            }
            break;

        case 'D':
            if(g1State == 1 && ghost1Dir == 'A') {
                if((pacX == (ghost1_x+1)) && (pacY == ghost1_y))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g1State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
                
            } if(g2State == 1 && ghost2Dir == 'A') {
                if((pacX == (ghost2_x+1)) && (pacY == ghost2_y))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g2State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
                
            } if(g3State == 1 && ghost3Dir == 'A') {
                if((pacX == (ghost3_x+1)) && (pacY == ghost3_y))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g3State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
                
            } if(g4State == 1 && ghost4Dir == 'A') {
                if((pacX == (ghost4_x+1)) && (pacY == ghost4_y))
                {//if power on (1) then ghost is eaten (KAO)
                    if(power == 1)
                    {
                        g4State = 0;
                    }
                    else
                    {
                        gameOverScreen();
                        return;
                    }
                }
            }
            break;
    }

        //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        // PACMAN 2 SWAP CHECK FOR CO-OP (KAO) *same as Pac*
        //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        if(isCoop == TRUE)
        {
            switch(pac2Dir)
            {
                case 'W':
                if(g1State == 1 && ghost1Dir == 'S') {
                    if((pac2Y == (ghost1_y+1)) && (pac2X == ghost1_x))
                    {
                        if(power == 1)
                        {
                            g1State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g2State == 1 && ghost2Dir == 'S') {
                    if((pac2Y == (ghost2_y+1)) && (pac2X == ghost2_x))
                    {
                        if(power == 1)
                        {
                            g2State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g3State == 1 && ghost3Dir == 'S') {
                    if((pac2Y == (ghost3_y+1)) && (pac2X == ghost3_x))
                    {
                        if(power == 1)
                        {
                            g3State = 0;
                        }
                        else {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g4State == 1 && ghost4Dir == 'S') {
                    if((pac2Y == (ghost4_y+1)) && (pac2X == ghost4_x))
                    {
                        if(power == 1)
                        {
                            g4State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }
                break;


            case 'S':
                if(g1State == 1 && ghost1Dir == 'W'){
                    if((pac2Y == (ghost1_y-1)) && (pac2X == ghost1_x))
                    {
                        if(power == 1)
                        {
                            g1State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g2State == 1 && ghost2Dir == 'W') {
                    if((pac2Y == (ghost2_y-1)) && (pac2X == ghost2_x))
                    {
                        if(power == 1)
                        {
                            g2State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g3State == 1 && ghost3Dir == 'W') {
                    if((pac2Y == (ghost3_y-1)) && (pac2X == ghost3_x))
                    {
                        if(power == 1)
                        {
                            g3State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g4State == 1 && ghost4Dir == 'W') {
                    if((pac2Y == (ghost4_y-1)) && (pac2X == ghost4_x))
                    {
                        if(power == 1)
                        {
                            g4State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }
                break;


            case 'A':
                if(g1State == 1 && ghost1Dir == 'D') {
                    if((pac2X == (ghost1_x-1)) && (pac2Y == ghost1_y))
                    {
                        if(power == 1)
                        {
                            g1State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g2State == 1 && ghost2Dir == 'D') {
                    if((pac2X == (ghost2_x-1)) && (pac2Y == ghost2_y))
                    {
                        if(power == 1)
                        {
                            g2State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g3State == 1 && ghost3Dir == 'D') {
                    if((pac2X == (ghost3_x-1)) && (pac2Y == ghost3_y))
                    {
                        if(power == 1)
                        {
                            g3State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g4State == 1 && ghost4Dir == 'D') {
                    if((pac2X == (ghost4_x-1)) && (pac2Y == ghost4_y))
                    {
                        if(power == 1)
                        {
                            g4State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }
                break;


            case 'D':
                if(g1State == 1 && ghost1Dir == 'A') {
                    if((pac2X == (ghost1_x+1)) && (pac2Y == ghost1_y))
                    {
                        if(power == 1)
                        {
                            g1State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g2State == 1 && ghost2Dir == 'A') {
                    if((pac2X == (ghost2_x+1)) && (pac2Y == ghost2_y))
                    {
                        if(power == 1)
                        {
                            g2State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g3State == 1 && ghost3Dir == 'A') {
                    if((pac2X == (ghost3_x+1)) && (pac2Y == ghost3_y))
                    {
                        if(power == 1)
                        {
                            g3State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }

                if(g4State == 1 && ghost4Dir == 'A') {
                    if((pac2X == (ghost4_x+1)) && (pac2Y == ghost4_y))
                    {
                        if(power == 1)
                        {
                            g4State = 0;
                        }
                        else
                        {
                            gameOverScreen();
                            return;
                        }
                    }
                }
                break;
            }
        }
}

//----------------------------------------------------
// GAME OVER SCREEN: (EH)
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
    attron(COLOR_PAIR(5)); 
    printw("Press ANY KEY to QUIT");
    attroff(COLOR_PAIR(5));

    refresh();
    getch();
    endwin();
    gameOver = TRUE;
}

//----------------------------------------------------
// WINNING SCREEN: (EH)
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
    attron(COLOR_PAIR(3)); 
    printw("Press ANY KEY to QUIT");
    attroff(COLOR_PAIR(3));
    refresh();
    getch();
    endwin();
    gameOver = TRUE;
}