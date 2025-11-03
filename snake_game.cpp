#include <stdio.h>    // For printf, scanf, FILE, fopen, etc.
#include <stdlib.h>   // For system("cls"), rand, exit
#include <conio.h>    // For kbhit, getch
#include <windows.h>  // For gotoxy and console functions
#include <time.h>     // For time, srand
#include <ctype.h>    // For toupper
#include <unistd.h>   // For usleep (MinGW provides this)

// Define arrow key keycodes
#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77

// --- Global Variables ---
int length;
int life;
int key; // Store the current direction key

struct coordinate {
    int x;
    int y;
    int direction; 
};

typedef struct coordinate coordinate;

coordinate head, food;
coordinate body[500]; // One array for the whole snake

// --- Function Prototypes ---
void gotoxy(int x, int y);
void load();
void Print();
void records();
void move();
void Food(coordinate tail); // Needs to know the tail to grow
void score();
void draw_border_once(); // RENAMED: This is called only one time
void exit_game(int check); 
void reset_game_state();
void game_over();
int score_only();
void draw_food(); // New function to just draw the food


// --- Main Function ---
int main()
{
    // Set up the random number generator
    srand(time(NULL)); 

    Print(); // Show instructions
    system("cls");
    load(); // Show loading bar
    
    life = 3;   // Set starting lives
    reset_game_state(); // Set initial snake position
    
    // --- FLICKER FIX ---
    system("cls"); // Clear the screen one last time
    draw_border_once(); // Draw the border just once
    Food(body[length-1]); // Place the first piece of food
    
    move();     // Start the main game loop
    
    return 0;
}

// --- Main Game Loop (FIXED) ---
void move() {
    int a, i;
    int check_collision = 0; 
    coordinate tail; 

    while (life > 0) {
        
        // --- 1. HANDLE INPUT ---
        if (kbhit()) { 
            a = getch(); 

            if (a == 27) { // 27 is ESC
                game_over();
            }

            if (a == 224 || a == 0) {
                key = getch(); // Get the *real* key code

                if ((key == RIGHT && head.direction != LEFT) ||
                    (key == LEFT && head.direction != RIGHT) ||
                    (key == UP && head.direction != DOWN) ||
                    (key == DOWN && head.direction != UP))
                {
                    head.direction = key;
                }
            }
        }

        // --- 2. UPDATE GAME LOGIC ---

        // --- FLICKER FIX ---
        // Store the tail position *before* moving
        tail = body[length - 1];
        // Erase the old tail by drawing a space
        gotoxy(tail.x, tail.y);
        printf(" ");

        // Move the body
        for (i = length - 1; i > 0; i--) {
            body[i] = body[i - 1];
        }
        body[0] = head;
        
        // Move the 'head' variable to its new position
        if (head.direction == RIGHT) head.x++;
        else if (head.direction == LEFT) head.x--;
        else if (head.direction == DOWN) head.y++;
        else if (head.direction == UP) head.y--;

        // --- 3. CHECK FOR COLLISIONS ---
        if (head.x <= 10 || head.x >= 70 || head.y <= 10 || head.y >= 30) {
            check_collision = 1;
        }
        for (i = 1; i < length; i++) {
            if (head.x == body[i].x && head.y == body[i].y) {
                check_collision = 1;
                break;
            }
        }
        exit_game(check_collision); 
        check_collision = 0; 

        Food(tail); // Check if food is eaten

        // --- 4. RENDER THE GAME ---
        
        // --- FLICKER FIX ---
        // We only draw the parts that changed:
        
        // 1. Draw the new head
        gotoxy(head.x, head.y);
        if(head.direction == RIGHT) printf(">");
        else if(head.direction == LEFT) printf("<");
        else if(head.direction == UP) printf("^");
        else if(head.direction == DOWN) printf("v");

        // 2. Draw the "neck" (where the head used to be)
        gotoxy(body[0].x, body[0].y);
        printf("*");
        
        // 3. Update the score display
        score(); 
        
        fflush(stdout); // Flush output to the screen

        // --- 5. DELAY ---
        long delay = 100000 - (length * 1000); 
        if (delay < 20000) { 
            delay = 20000;
        }
        usleep(delay);
    }
    
    game_over();
}

// --- Utility Functions ---

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void load() {
    int r;
    gotoxy(36, 14);
    printf("Loading...");
    gotoxy(30, 15);
    for (r = 1; r <= 20; r++) {
        usleep(50000); // 50 milliseconds
        printf("%c", 177);
    }
    getch();
}

// --- Game Logic Functions ---

// New function to just draw the food
void draw_food() {
    gotoxy(food.x, food.y);
    printf("F");
}

void Food(coordinate tail) {
    if (head.x == food.x && head.y == food.y) {
        length++; 
        body[length - 1] = tail; 

        food.x = (rand() % 58) + 11; // 11 to 69
        food.y = (rand() % 18) + 11; // 11 to 29
        draw_food(); // Draw the new food
    }
    else if (food.x == 0) { // This generates the *first* piece of food
        food.x = (rand() % 58) + 11;
        food.y = (rand() % 18) + 11;
        draw_food();
    }
}

void exit_game(int check) {
    if (check != 0) { 
        life--; 
        if (life > 0) {
            // Erase the old snake
            for(int i = 0; i < length; i++) {
                gotoxy(body[i].x, body[i].y);
                printf(" ");
            }
            reset_game_state();
            usleep(500000); 
        }
    }
}

void reset_game_state() {
    int i;
    length = 5;
    head.x = 25;
    head.y = 20;
    head.direction = RIGHT;
    key = RIGHT; 
    
    // Set the initial body position
    for (i = 0; i < length; i++) {
        body[i].x = head.x - i;
        body[i].y = head.y;
    }
}

void game_over() {
    system("cls");
    gotoxy(30, 15);
    printf("All lives completed \n");
    gotoxy(30, 16);
    printf("Better Next Time !!! \n");
    gotoxy(30, 17);
    printf("Press any key to save score and quit.\n");
    
    getch(); 
    
    records();
    exit(0);
}


void draw_border_once() {
    // This function is called ONCE and does NOT clear the screen.
    int i;

    // Draw top and bottom walls
    for (i = 10; i < 71; i++) {
        gotoxy(i, 10);
        printf("!");
        gotoxy(i, 30);
        printf("!");
    }

    // Draw left and right walls
    for (i = 10; i < 31; i++) {
        gotoxy(10, i);
        printf("!");
        gotoxy(70, i);
        printf("!");
    }
}

void Print() {
    printf("\tWelcome to my mini snake game\n");
    printf("\tPress any key to continue\n");
    getch();
    system("cls");
    printf("\tGame Instructions:\n");
    printf("\n- Use arrow keys to move the snake.\n");
    printf("- You will be provided food at specific coordinates which you have to eat.\n");
    printf("- Every time you eat a food, the length of the snake will increase.\n");
    printf("- You will have 3 lives. Your life decreases if you hit the wall or yourself.\n");
    printf("- Press ESC to exit the game.\n");
    printf("\n\nPress any key to play the game...\n");
    getch();
}

void records() {
    char plname[20], nplname[20], cha;
    int i, j, px;
    FILE *info; 

    info = fopen("record.txt", "a+"); 
    if (info == NULL) {
        printf("Error: Could not open record file.\n");
        return;
    }

    system("cls");
    printf("Enter your name: ");
    scanf(" %[^\n]", plname); 

    for (j = 0; plname[j] != '\0'; j++) {
        nplname[j] = toupper(plname[j]);
    }
    nplname[j] = '\0'; 

    fprintf(info, "Player Name: %s\n", nplname);

    time_t mytime;
    mytime = time(NULL);
    fprintf(info, "Played Date: %s", ctime(&mytime)); 

    px = score_only();
    fprintf(info, "Score: %d\n", px);

    for (i = 0; i < 50; i++) {
        fprintf(info, "_");
    }
    fprintf(info, "\n");
    fclose(info); 

    printf("\nWanna see past records? (y/n): ");
    cha = getch();
    system("cls");

    if (cha == 'y' || cha == 'Y') {
        info = fopen("record.txt", "r"); 
        if (info == NULL) return;
        
        while ((cha = getc(info)) != EOF) {
            putchar(cha);
        }
        fclose(info);
    }
    getch(); 
}

void score() {
    int current_score = length - 5;
    gotoxy(20, 8);
    printf("SCORE: %d", current_score);
    gotoxy(58, 8);
    printf("LIFE: %d", life);
}

int score_only() {
    int score = length - 5;
    return score;
}