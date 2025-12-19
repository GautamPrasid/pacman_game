#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define WIDTH 28
#define HEIGHT 20
#define NUM_GHOSTS 6
#define MAX_USERNAME_LEN 50
#define MAX_PASSWORD_LEN 50
#define USER_DATA_FILE "users.csv"

// -------------------- Forward Declarations --------------------
void saveGame();
int loadGame();

// -------------------- Structs --------------------
typedef struct {
    char username[MAX_USERNAME_LEN];
    char name[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    int code;
    int highscore;
    int lastplay;
} UserInfo;

struct Ghost {
    int x, y;
    char symbol;
    bool vulnerable;
} ghosts[NUM_GHOSTS];

// -------------------- Globals --------------------
char pacmanMap[HEIGHT][WIDTH + 1] = {
    "############################",
    "#............##............#",
    "#.####.#####.##.#####.####.#",
    "#.#  #.#   #.##.#   #.#  #.#",
    "#.####.#####.##.#####.####.#",
    "#..........................#",
    "#.####.##.########.##.####.#",
    "#......##....##....##......#",
    "######.##### ## #####.######",
    "######.#          #.###### #", // restored original-length row
    "######.# ######## #.###### #",
    "######.# ######## #.###### #",
    "######.# ######## #.###### #",
    "#............##............#",
    "#.####.#####.##.#####.####.#",
    "#.#  #.#   #.##.#   #.#  #.#",
    "#.####.#####.##.#####.####.#",
    "#..........................#",
    "#.####.##.########.##.####.#",
    "#P.......................G.#"
};

int pacmanX = 1, pacmanY = 1;
int score = 0;
int lives = 3;
bool gameRunning = true;

char currentUsername[MAX_USERNAME_LEN];
char currentPassword[MAX_PASSWORD_LEN];
char currentName[MAX_USERNAME_LEN];
int currentCode = 0;
int currentHighScore = 0;
int currentLastPlay = 0;

int useArrows = 1; // 1 = Arrow keys, 0 = WASD
int ghostCount = NUM_GHOSTS;

// -------------------- Utility Functions --------------------
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void trim(char *str) {
    int i;
    for (i = strlen(str) - 1; i >= 0 && (str[i] == '\n' || str[i] == ' '); i--)
        str[i] = '\0';
}

void setFullScreen() {
    HWND consoleWindow = GetConsoleWindow();
    ShowWindow(consoleWindow, SW_MAXIMIZE);
}

void pauseGame() {
    printf("Game paused. Press any key to continue...\n");
    getch();
}

void showInstructions() {
    setColor(11);
    printf("\nInstructions:\n");
    setColor(7);
    printf("Use Arrow keys or WASD to move Pac-Man (C).\n");
    printf("Eat all the dots (.) to win. Avoid ghosts (1-6)!\n");
    printf("Eat power pellets (O) to make ghosts vulnerable.\n");
    printf("Press Q to quit during the game.\n");
}

// -------------------- Map & State Functions --------------------
void displayMap() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            char c = pacmanMap[i][j];
            if (c == '#') {
                setColor(9); // Blue for walls
                putchar(c);
                setColor(7);
            } else if (c == '.') {
                setColor(10); // Bright green for dots
                putchar(c);
                setColor(7);
            } else if (c == 'P') {
                setColor(14); // Yellow for Pac-Man
                putchar(c);
                setColor(7);
            } else if (c == 'G') {
                setColor(12); // Red for Ghost
                putchar(c);
                setColor(7);
            } else {
                putchar(c);
            }
        }
        putchar('\n');
    }
}

void drawMap() {
    system("cls");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacmanX && y == pacmanY) {
                setColor(14); // Yellow for Pac-Man
                printf("C");
                setColor(7);
            } else {
                bool ghostHere = false;
                for (int g = 0; g < ghostCount; g++) {
                    if (ghosts[g].x == x && ghosts[g].y == y) {
                        setColor(12 + g);
                        printf("%c", ghosts[g].symbol);
                        setColor(7);
                        ghostHere = true;
                        break;
                    }
                }
                if (!ghostHere) {
                    if (pacmanMap[y][x] == '.') {
                        setColor(10); // Green for dots
                        printf("%c", pacmanMap[y][x]);
                        setColor(7);
                    } else if (pacmanMap[y][x] == 'O') {
                        setColor(11); // Cyan for power pellet
                        printf("%c", pacmanMap[y][x]);
                        setColor(7);
                    } else {
                        printf("%c", pacmanMap[y][x]);
                    }
                }
            }
        }
        printf("\n");
    }
    setColor(10);
    printf("Score: %d   ", score);
    setColor(12);
    printf("Lives: %d\n", lives);
    setColor(7);
    printf("Controls: Arrow keys or WASD to move, Q to quit\n");
}

void resetGameState() {
    const char originalMap[HEIGHT][WIDTH+1] = {
        "############################",
        "#............##............#",
        "#.####.#####.##.#####.####.#",
        "#.#  #.#   #.##.#   #.#  #.#",
        "#.####.#####.##.#####.####.#",
        "#..........................#",
        "#.####.##.########.##.####.#",
        "#......##....##....##......#",
        "######.##### ## #####.######",
        "######.#          #.###### #", // restored original-length row
        "######.# ######## #.###### #",
        "######.# ######## #.###### #",
        "######.# ######## #.###### #",
        "#............##............#",
        "#.####.#####.##.#####.####.#",
        "#.#  #.#   #.##.#   #.#  #.#",
        "#.####.#####.##.#####.####.#",
        "#..........................#",
        "#.####.##.########.##.####.#",
        "#P.......................G.#"
    };
    memcpy(pacmanMap, originalMap, sizeof(pacmanMap));
    pacmanX = 1;
    pacmanY = 1;
    score = 0;
    lives = 3;
    gameRunning = true;
}

void initGhosts() {
    for (int i = 0; i < ghostCount; i++) {
        int gx, gy, overlap;
        do {
            gx = rand() % WIDTH;
            gy = rand() % HEIGHT;
            overlap = 0;
            if (pacmanMap[gy][gx] == '#' || (gx == pacmanX && gy == pacmanY))
                overlap = 1;
            for (int j = 0; j < i; j++) {
                if (ghosts[j].x == gx && ghosts[j].y == gy) {
                    overlap = 1;
                    break;
                }
            }
        } while (overlap);
        ghosts[i].x = gx;
        ghosts[i].y = gy;
        ghosts[i].symbol = '1' + i;
        ghosts[i].vulnerable = false;
    }
}

void resetGhosts() {
    initGhosts();
}

bool isWall(int x, int y) {
    return pacmanMap[y][x] == '#';
}

bool isGhostAt(int x, int y) {
    for (int i = 0; i < ghostCount; i++)
        if (ghosts[i].x == x && ghosts[i].y == y)
            return true;
    return false;
}

bool isValidMove(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && pacmanMap[y][x] != '#';
}

bool powerPelletActive() {
    for (int i = 0; i < ghostCount; i++)
        if (ghosts[i].vulnerable)
            return true;
    return false;
}

// -------------------- User/Account Functions --------------------
void showUserInfo() {
    setColor(11);
    printf("\n=== User Info ===\n");
    setColor(7);
    printf("Username: "); setColor(10); printf("%s\n", currentUsername); setColor(7);
    printf("Name: "); setColor(10); printf("%s\n", currentName); setColor(7);
    printf("User Code: "); setColor(14); printf("%d\n", currentCode); setColor(7);
    printf("High Score: "); setColor(13); printf("%d\n", currentHighScore); setColor(7);
    printf("Last Play: ");
    if (currentLastPlay > 0) {
        time_t t = currentLastPlay;
        setColor(15); printf("%s", ctime(&t)); setColor(7);
    } else {
        setColor(15); printf("Never\n"); setColor(7);
    }
}

void updateUserStats(int newScore) {
    FILE *file = fopen(USER_DATA_FILE, "r");
    FILE *temp = fopen("users_temp.csv", "w");
    char tempUser[MAX_USERNAME_LEN], tempName[MAX_USERNAME_LEN], tempPass[MAX_PASSWORD_LEN];
    int tempCode, tempHigh, tempTime;
    int now = (int)time(NULL);
    if (file && temp) {
        while (fscanf(file, "%49[^,],%49[^,],%49[^,],%d,%d,%d\n", tempUser, tempName, tempPass, &tempCode, &tempHigh, &tempTime) == 6) {
            if (strcmp(currentUsername, tempUser) == 0) {
                if (newScore > tempHigh) tempHigh = newScore;
                tempTime = now;
                currentHighScore = tempHigh;
                currentLastPlay = tempTime;
            }
            fprintf(temp, "%s,%s,%s,%d,%d,%d\n", tempUser, tempName, tempPass, tempCode, tempHigh, tempTime);
        }
        fclose(file);
        fclose(temp);
        remove(USER_DATA_FILE);
        rename("users_temp.csv", USER_DATA_FILE);
    }
}

void deleteAccount() {
    char confirm[10];
    printf("\nAre you sure you want to delete your account? This cannot be undone. (yes/no): ");
    fgets(confirm, sizeof(confirm), stdin);
    confirm[strcspn(confirm, "\n")] = 0;
    if (strcmp(confirm, "yes") != 0) {
        printf("Account deletion cancelled.\n");
        return;
    }

    FILE *file = fopen(USER_DATA_FILE, "r");
    FILE *temp = fopen("users_temp.csv", "w");
    char tempUser[MAX_USERNAME_LEN], tempName[MAX_USERNAME_LEN], tempPass[MAX_PASSWORD_LEN];
    int tempCode, tempHigh, tempTime;
    int deleted = 0;

    if (file && temp) {
        while (fscanf(file, "%49[^,],%49[^,],%49[^,],%d,%d,%d\n", tempUser, tempName, tempPass, &tempCode, &tempHigh, &tempTime) == 6) {
            if (strcmp(currentUsername, tempUser) == 0 && currentCode == tempCode) {
                deleted = 1;
                continue;
            }
            fprintf(temp, "%s,%s,%s,%d,%d,%d\n", tempUser, tempName, tempPass, tempCode, tempHigh, tempTime);
        }
        fclose(file);
        fclose(temp);
        remove(USER_DATA_FILE);
        rename("users_temp.csv", USER_DATA_FILE);
    }
    if (deleted) {
        printf("Account deleted successfully. Returning to home page...\n");
        system("cls");
    } else {
        printf("Account deletion failed.\n");
    }
}

int registerUser() {
    char username[MAX_USERNAME_LEN], name[MAX_USERNAME_LEN], password[MAX_PASSWORD_LEN];
    int code, codeExists;
    printf("=== Pac-Man Register ===\n");
    printf("Choose a username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;

    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Choose a numeric password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;

    // Check if password is numeric
    for (int i = 0; password[i]; i++) {
        if (!isdigit(password[i])) {
            printf("Password must be a number.\n");
            return 0;
        }
    }

    // Check if username already exists
    FILE *file = fopen(USER_DATA_FILE, "r");
    char tempUser[MAX_USERNAME_LEN], tempName[MAX_USERNAME_LEN], tempPass[MAX_PASSWORD_LEN];
    int tempCode, tempHigh, tempTime;
    if (file) {
        while (fscanf(file, "%s %s %s %d %d %d", tempUser, tempName, tempPass, &tempCode, &tempHigh, &tempTime) == 6) {
            if (strcmp(username, tempUser) == 0) {
                printf("Username already exists. Try another.\n");
                fclose(file);
                return 0;
            }
        }
        fclose(file);
    }

    // Generate a unique code between 0 and 100
    do {
        codeExists = 0;
        code = rand() % 101;
        file = fopen(USER_DATA_FILE, "r");
        if (file) {
            while (fscanf(file, "%s %s %s %d %d %d", tempUser, tempName, tempPass, &tempCode, &tempHigh, &tempTime) == 6) {
                if (tempCode == code) {
                    codeExists = 1;
                    break;
                }
            }
            fclose(file);
        }
    } while (codeExists);

    // Save new user with highscore=0 and lastplay=0
    file = fopen(USER_DATA_FILE, "a");
    if (!file) {
        printf("Error saving user.\n");
        return 0;
    }
    fprintf(file, "%s,%s,%s,%d,%d,%d\n", username, name, password, code, 0, 0);
    fclose(file);
    printf("Registration successful! Your user code is: %d\n", code);
    printf("Please remember your user code for login.\n");
    system("cls");
    return 1;
}

int loginUser() {
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    printf("=== Pac-Man Login ===\n");
    printf("Username: ");
    fgets(username, sizeof(username), stdin);
    trim(username);

    printf("Password: ");
    fgets(password, sizeof(password), stdin);
    trim(password);

    FILE *file = fopen(USER_DATA_FILE, "r");
    char tempUser[MAX_USERNAME_LEN], tempName[MAX_USERNAME_LEN], tempPass[MAX_PASSWORD_LEN];
    int tempCode, tempHigh, tempTime;
    int found = 0;

    if (file) {
        while (fscanf(file, "%49[^,],%49[^,],%49[^,],%d,%d,%d\n", tempUser, tempName, tempPass, &tempCode, &tempHigh, &tempTime) == 6) {
            trim(tempUser);
            trim(tempPass);
            if (strcmp(username, tempUser) == 0 && strcmp(password, tempPass) == 0) {
                // Login success
                strcpy(currentUsername, tempUser);
                strcpy(currentName, tempName);
                currentCode = tempCode;
                currentHighScore = tempHigh;
                currentLastPlay = tempTime;
                found = 1;
                break;
            }
        }
        fclose(file);
    }
    if (found) {
        system("cls");
        return 1;
    } else {
        printf("Login failed. Username or password incorrect.\n");
        return 0;
    }
}

// -------------------- Game Logic Functions --------------------
void movePacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;
    if (newX < 0 || newX >= WIDTH || newY < 0 || newY >= HEIGHT) return;
    if (pacmanMap[newY][newX] == '#') return;
    if (pacmanMap[newY][newX] == '.') {
        score += 10;
        pacmanMap[newY][newX] = ' ';
        // Beep(1000, 50); // Eating dot sound
    }
    pacmanX = newX;
    pacmanY = newY;
}

void respawnGhost(int ghostIndex) {
    int gx, gy, overlap;
    do {
        gx = rand() % WIDTH;
        gy = rand() % HEIGHT;
        overlap = 0;
        if (pacmanMap[gy][gx] == '#' || (gx == pacmanX && gy == pacmanY))
            overlap = 1;
        for (int j = 0; j < NUM_GHOSTS; j++) {
            if (j != ghostIndex && ghosts[j].x == gx && ghosts[j].y == gy) {
                overlap = 1;
                break;
            }
        }
    } while (overlap);
    ghosts[ghostIndex].x = gx;
    ghosts[ghostIndex].y = gy;
}

void moveGhosts() {
    for (int i = 0; i < ghostCount; i++) {
        int dx = 0, dy = 0;
        // 70% chance to chase, 30% random move
        if (rand() % 10 < 7) {
            if (ghosts[i].x < pacmanX) dx = 1;
            else if (ghosts[i].x > pacmanX) dx = -1;
            if (ghosts[i].y < pacmanY) dy = 1;
            else if (ghosts[i].y > pacmanY) dy = -1;
        } else {
            int dir = rand() % 4;
            dx = (dir == 0) - (dir == 1);
            dy = (dir == 2) - (dir == 3);
        }

        int newX = ghosts[i].x + dx;
        int newY = ghosts[i].y + dy;
        // Don't move into walls or outside map or onto another ghost
        int valid = 1;
        if (newX < 0 || newX >= WIDTH || newY < 0 || newY >= HEIGHT) valid = 0;
        else if (pacmanMap[newY][newX] == '#') valid = 0;
        else {
            for (int j = 0; j < NUM_GHOSTS; j++) {
                if (i != j && ghosts[j].x == newX && ghosts[j].y == newY) {
                    valid = 0;
                    break;
                }
            }
        }
        if (valid) {
            ghosts[i].x = newX;
            ghosts[i].y = newY;
        }

        // Collision with Pac-Man
        if (ghosts[i].x == pacmanX && ghosts[i].y == pacmanY) {
            if (ghosts[i].vulnerable) {
                respawnGhost(i);
                score += 200;
            } else {
                lives--;
                if (lives <= 0) {
                    gameRunning = false;
                } else {
                    pacmanX = 1;
                    pacmanY = 1;
                }
            }
        }
    }
}

void checkPowerPellets() {
    if (pacmanMap[pacmanY][pacmanX] == 'O') {
        score += 50;
        pacmanMap[pacmanY][pacmanX] = ' ';
        for (int i = 0; i < NUM_GHOSTS; i++) {
            ghosts[i].vulnerable = true;
        }
        // Beep(1200, 150); // Beep when eating a power pellet
        // No timer for vulnerability in this version
    }
}

void handleCollision(int ghostIndex) {
    if (ghosts[ghostIndex].vulnerable) {
        respawnGhost(ghostIndex);
        score += 200;
        // Beep(600, 200); // Eating ghost sound
    } else {
        lives--;
        // Beep(300, 500); // Death sound
        if (lives <= 0) {
            gameRunning = false;
        } else {
            pacmanX = 1;
            pacmanY = 1;
        }
    }
}

void gameLoop() {
    int input;
    while (gameRunning) {
        drawMap();
        input = getch();
        if (input == 0xE0) {
            input = getch();
            switch (input) {
                case 72: movePacman(0, -1); break;
                case 75: movePacman(-1, 0); break;
                case 77: movePacman(1, 0); break;
                case 80: movePacman(0, 1); break;
            }
        } else {
            switch (tolower(input)) {
                case 'w': movePacman(0, -1); break;
                case 'a': movePacman(-1, 0); break;
                case 's': movePacman(0, 1); break;
                case 'd': movePacman(1, 0); break;
                case 'q': gameRunning = false; break;
                case 'p': 
                    pauseGame();
                    saveGame();
                    break;
            }
        }
        checkPowerPellets();
        
        // Add delay for smoother gameplay
        Sleep(100);

        // Check win condition BEFORE moving ghosts
        bool dotsRemaining = false;
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (pacmanMap[y][x] == '.') {
                    dotsRemaining = true;
                    break;
                }
            }
            if (dotsRemaining) break;
        }
        if (!dotsRemaining) {
            gameRunning = false;
            continue;
        }
        moveGhosts();

        // Check win condition again
        dotsRemaining = false;
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (pacmanMap[y][x] == '.') {
                    dotsRemaining = true;
                    break;
                }
            }
            if (dotsRemaining) break;
        }
        if (!dotsRemaining) {
            gameRunning = false;
        }
    }

    drawMap();
    printf("\n");
    setColor(13);
    printf("===============================================================================\n");
    setColor(7);
    if (lives <= 0) {
        system("cls"); // Clear the screen
        setColor(12);
        printf("\n\n");
        printf("  GAME OVER\n");
        setColor(13); 
        printf("=====================================================================\n");
        setColor(7);
        printf("Game Over! You lost all your lives.\n");
        setColor(13);
        printf("=====================================================================\n");
        setColor(10);
        printf("Final Score: %d\n", score);
        setColor(7);
        printf("Press any key to exit...\n");
        getch();
        system("cls");
        return;
    } else {
        setColor(10);
        printf("   _____          _____     \n");
        printf("  / ____|       / _____|    \n");
        printf(" | |  __|       | |  __|    \n");
        printf(" | | |_ |       | | |_ |    \n");
        printf(" | |__| |       | |___||    \n");
        printf("  \\_____|      \\_____|    \n");
        printf("\nGG! You've eaten all the dots!\n");
        setColor(7);
    }
    setColor(13);
    printf("====================================\n");
    setColor(7);
    printf("Final Score: %d\n", score);
    printf("Press any key to exit...\n");
    getch();
    system("cls");
}

// -------------------- Settings Functions --------------------
void showSettingsMenu() {
    int settingChoice;
    do {
        setColor(11);
        printf("\n=== Settings ===\n");
        setColor(7);
        printf("1. Change Controls (Current: %s)\n", useArrows ? "Arrow Keys" : "WASD");
        printf("2. Change Number of Ghosts (Current: %d)\n", ghostCount);
        printf("3. Back\n");
        printf("Choose option: ");
        scanf("%d", &settingChoice);
        getchar();
        if (settingChoice == 1) {
            useArrows = !useArrows;
            printf("Controls set to %s.\n", useArrows ? "Arrow Keys" : "WASD");
        } else if (settingChoice == 2) {
            printf("Enter number of ghosts (1-%d): ", NUM_GHOSTS);
            int n;
            scanf("%d", &n);
            getchar();
            if (n >= 1 && n <= NUM_GHOSTS) {
                ghostCount = n;
                printf("Ghost count set to %d.\n", ghostCount);
            } else {
                printf("Invalid number.\n");
            }
        }
    } while (settingChoice != 3);
}

void chooseDifficulty() {
    int diff;
    printf("\nSelect Difficulty:\n");
    printf("1. Easy  (Fewer ghosts, slower, more lives)\n");
    printf("2. Hard  (More ghosts, faster, fewer lives)\n");
    printf("Choose option: ");
    scanf("%d", &diff);
    getchar();
    if (diff == 2) {
        ghostCount = NUM_GHOSTS;
        lives = 2;
        // Optionally: set a global ghostSpeed = 1 (faster)
    } else {
        ghostCount = 3;
        lives = 5;
        // Optionally: set a global ghostSpeed = 2 (slower)
    }
}

// -------------------- Save/Load Functions --------------------
void saveGame() {
    FILE *f = fopen("savegame.dat", "wb");
    if (!f) {
        printf("Error saving game!\n");
        return;
    }
    fwrite(&pacmanMap, sizeof(pacmanMap), 1, f);
    fwrite(&pacmanX, sizeof(pacmanX), 1, f);
    fwrite(&pacmanY, sizeof(pacmanY), 1, f);
    fwrite(&score, sizeof(score), 1, f);
    fwrite(&lives, sizeof(lives), 1, f);
    fwrite(&ghostCount, sizeof(ghostCount), 1, f);
    fwrite(ghosts, sizeof(ghosts), 1, f);
    fclose(f);
    printf("Game saved!\n");
}

int loadGame() {
    FILE *f = fopen("savegame.dat", "rb");
    if (!f) {
        printf("No saved game found.\n");
        return 0;
    }
    fread(&pacmanMap, sizeof(pacmanMap), 1, f);
    fread(&pacmanX, sizeof(pacmanX), 1, f);
    fread(&pacmanY, sizeof(pacmanY), 1, f);
    fread(&score, sizeof(score), 1, f);
    fread(&lives, sizeof(lives), 1, f);
    fread(&ghostCount, sizeof(ghostCount), 1, f);
    fread(ghosts, sizeof(ghosts), 1, f);
    fclose(f);
    printf("Game loaded!\n");
    return 1;
}

// -------------------- Main Function --------------------
int main() {
    setFullScreen(); // Make console full screen
    srand((unsigned int)time(NULL));
    int exitProgram = 0;
    while (!exitProgram) {
        int choice, loggedIn = 0;
        setColor(11);
        printf("\n====================================\n");
        printf("      ");
        setColor(14);
        printf("Simple Pac-Man Game\n");
        setColor(11);
        printf("====================================\n");
        setColor(10);
        printf("    _____                     \n");
        printf("   /     >   . . .            \n");
        printf("  | () ()                     \n");
        printf("   \\_____/                   \n");
        printf("                              \n");
        printf("   PAC-MAN EATS THE DOTS!     \n");
        setColor(11);
        printf("====================================\n");
        setColor(7);

        do {
            setColor(14);
            printf("\n1. "); setColor(10); printf("Login\n");
            setColor(14); printf("2. "); setColor(11); printf("Register\n");
            setColor(7);  printf("Choose option: ");
            scanf("%d", &choice);
            getchar();
            if (choice == 1) {
                system("cls"); // Clear screen before login
                loggedIn = loginUser();
            } else if (choice == 2) {
                system("cls"); // Clear screen before register
                registerUser();
            } else {
                setColor(12);
                printf("Invalid option.\n");
                setColor(7);
            }
        } while (!loggedIn);

        int landingChoice;
        int accountDeleted = 0;
        do {
            setColor(11);
            printf("\n=== Welcome, %s ===\n", currentUsername);
            setColor(7);
            printf("1. "); setColor(10); printf("New Game\n");
            setColor(7); printf("2. "); setColor(13); printf("Resume Saved Game\n");
            setColor(7); printf("3. "); setColor(14); printf("Show User Info\n");
            setColor(7); printf("4. "); setColor(11); printf("Settings\n");
            setColor(7); printf("5. "); setColor(12); printf("Delete Account\n");
            setColor(7); printf("6. "); setColor(8);  printf("Logout\n");
            setColor(7); printf("Choose option: ");

            scanf("%d", &landingChoice);
            getchar();

            if (landingChoice == 1) {
                chooseDifficulty();
                resetGameState();
                initGhosts();
                printf("Press any key to start...");
                getch();
                gameLoop();
                updateUserStats(score);
            } else if (landingChoice == 2) {
                if (loadGame()) {
                    gameRunning = true;
                    gameLoop();
                    updateUserStats(score);
                }
            } else if (landingChoice == 3) {
                showUserInfo();
            } else if (landingChoice == 4) {
                showSettingsMenu();
            } else if (landingChoice == 5) {
                deleteAccount();
                accountDeleted = 1;
                break;
            } else if (landingChoice == 6) {
                printf("Logging out...\n");
                break;
            } else {
                printf("Invalid option.\n");
            }
        } while (landingChoice != 6 && landingChoice != 5);

        if (accountDeleted) {
            continue; // Go back to login/register
        } else if (landingChoice == 6) {
            system("cls"); // Optional: clear screen on logout
            continue; // Go back to login/register
        }
    }
    return 0;
}
