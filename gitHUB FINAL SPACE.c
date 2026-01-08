#include <stdio.h>
#include <stdlib.h>
#include <conio.h>     // for _kbhit(), _getch()
#include <windows.h>   // for Sleep(), system("cls")

#define WIDTH 30
#define HEIGHT 20

// Game objects
int playerX;
int enemyX, enemyY;
int bulletX, bulletY;
int bulletActive = 0;
int score = 0;
int gameOver = 0;

// Clear the console screen
void clearScreen() {
    system("cls");  // works in Windows
}

// Move cursor to top-left (optional, smoother than cls but we keep both)
void moveCursorTopLeft() {
    COORD coord;
    coord.X = 0;
    coord.Y = 0;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Initialize game state
void initGame() {
    playerX = WIDTH / 2;
    enemyX = rand() % WIDTH;
    enemyY = 1;
    bulletActive = 0;
    score = 0;
    gameOver = 0;
}

// Draw the game screen
void draw() {
    int x, y;

    // Uncomment these two lines and comment clearScreen() to avoid flicker
    // moveCursorTopLeft();
    clearScreen();

    // Top border
    for (x = 0; x < WIDTH + 2; x++) {
        printf("#");
    }
    printf("\n");

    for (y = 0; y < HEIGHT; y++) {
        printf("#"); // left border
        for (x = 0; x < WIDTH; x++) {
            if (y == enemyY && x == enemyX) {
                printf("X"); // enemy
            } else if (y == HEIGHT - 1 && x == playerX) {
                printf("A"); // player ship
            } else if (bulletActive && y == bulletY && x == bulletX) {
                printf("|"); // bullet
            } else {
                printf(" ");
            }
        }
        printf("#\n"); // right border
    }

    // Bottom border
    for (x = 0; x < WIDTH + 2; x++) {
        printf("#");
    }
    printf("\n");

    printf("Score: %d\n", score);
    printf("Controls: A=Left, D=Right, SPACE=Shoot, Q=Quit\n");
}

// Handle keyboard input
void input() {
    if (_kbhit()) {
        char ch = _getch();
        if (ch == 'a' || ch == 'A') {
            if (playerX > 0) playerX--;
        } else if (ch == 'd' || ch == 'D') {
            if (playerX < WIDTH - 1) playerX++;
        } else if (ch == ' ') {
            // shoot
            if (!bulletActive) {
                bulletActive = 1;
                bulletX = playerX;
                bulletY = HEIGHT - 2; // just above player
            }
        } else if (ch == 'q' || ch == 'Q') {
            gameOver = 1;
        }
    }
}

// Update game logic
void update() {
    int speed = 1; // enemy speed (rows per update)

    // Move enemy down
    enemyY += speed;

    // If enemy reaches bottom, game over
    if (enemyY >= HEIGHT - 1) {
        gameOver = 1;
        return;
    }

    // Move bullet up
    if (bulletActive) {
        bulletY--;
        if (bulletY < 0) {
            bulletActive = 0;
        }
    }

    // Check collision: bullet hits enemy
    if (bulletActive && bulletX == enemyX && bulletY == enemyY) {
        score += 10;
        bulletActive = 0;
        // respawn enemy at random X, top
        enemyX = rand() % WIDTH;
        enemyY = 1;
    }

    // Optional: make enemy move horizontally a bit
    if (rand() % 10 < 3) { // random movement
        if (rand() % 2 == 0) {
            if (enemyX > 0) enemyX--;
        } else {
            if (enemyX < WIDTH - 1) enemyX++;
        }
    }
}

int main() {
    // Seed random number generator
    srand((unsigned int)GetTickCount());

    initGame();

    while (!gameOver) {
        draw();
        input();
        update();
        Sleep(80); // delay for frame speed (ms)
    }

    clearScreen();
    printf("GAME OVER!\n");
    printf("Your final score: %d\n", score);
    printf("Press any key to exit...\n");
    _getch();

    return 0;
}
