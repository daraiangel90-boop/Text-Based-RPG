#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ROOMS 7
#define SAVE_FILE "temple_save.txt"

// Player stats
int player_hp = 100;
int player_max_hp = 100;
int player_atk = 12;
int potions = 0;
int has_sword = 0;

char player_name[50] = "Adventurer";

int room_visited[NUM_ROOMS] = {0};
int position = 0;   // Made global for easy saving

struct Room {
    char name[40];
    char description[200];
};

struct Room rooms[NUM_ROOMS] = {
    {"Entrance Gate", "You stand at the grand stone gate of an ancient temple. Torchlight flickers on mossy walls."},
    {"Hall of Statues", "Massive stone statues line the hall. Their eyes seem to follow you as you walk."},
    {"Chamber of Echoes", "Your footsteps echo loudly. Strange carvings cover the walls."},
    {"Bridge of Trials", "A narrow stone bridge crosses a dark bottomless pit. Wind howls from below."},
    {"Library of the Lost", "Shelves of ancient scrolls and dusty books stretch into darkness."},
    {"Shrine of Shadows", "A small altar sits in the center. Shadows move on their own here."},
    {"Treasure Vault", "You have reached the heart of the temple. A powerful presence awaits..."}
};

// ====================== GRAND ASCII ART ======================
void display_room_art(int position) {
    printf("\n");
    switch (position) {
        case 0: printf("          _______________________________\n         /      ANCIENT TEMPLE GATE      \\\n        |   ===========================   |\n        |  |          ##########       |  |\n        |  |         ############      |  |\n        |  |        ##############     |  |\n        |  |___####################___|  |\n        |_________________________________|\n               TORCHES FLICKER...\n"); break;
        case 1: printf("   ===========================================\n     O      O      O      O      O      O      O   \n    /|\\   /|\\   /|\\   /|\\   /|\\   /|\\   /|\\  \n    / \\   / \\   / \\   / \\   / \\   / \\   / \\  \n   ===========================================\n          HALL OF ANCIENT STATUES\n"); break;
        case 2: printf("       ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n     ~~~        CHAMBER OF ECHOES        ~~~\n   /         #########################      \\\n  |         ###########################      |\n   \\_______________________________________/ \n          ECHOES REPEAT YOUR EVERY SOUND...\n"); break;
        case 3: printf("   ===============================================\n  /               BRIDGE OF TRIALS                 \\\n |          #############################            |\n  \\_______________________________________________/  \n         THE ABYSS AWAITS BELOW...\n"); break;
        case 4: printf("   ==============   ==============   ==============\n   | ########## |   | ########## |   | ########## |\n   |   BOOKS    |   |  SCROLLS   |   |   TOMES    |\n   ==============   ==============   ==============\n         LIBRARY OF THE LOST\n"); break;
        case 5: printf("               _________________\n              /      SHADOW      \\\n             |       SHRINE        |\n             |     ###########     |\n             |    #############    |\n              \\___________________/\n           SHADOWS WHISPER AROUND YOU...\n"); break;
        case 6: printf("      $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n     $$     TREASURE VAULT OF LEGENDS    $$\n    $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n   $$    #############################    $$\n  $$          FINAL BOSS AWAITS!           $$\n   $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$\n"); break;
    }
    printf("\n");
}

// Save Game Function
void save_game() {
    FILE *fp = fopen(SAVE_FILE, "w");
    if (fp == NULL) {
        printf("Error: Could not save game!\n");
        return;
    }

    fprintf(fp, "%s\n", player_name);
    fprintf(fp, "%d %d %d %d %d %d\n", player_hp, player_atk, potions, has_sword, position, NUM_ROOMS);
    
    for (int i = 0; i < NUM_ROOMS; i++) {
        fprintf(fp, "%d ", room_visited[i]);
    }
    fclose(fp);
    printf("Game Saved Successfully!\n");
}

// Load Game Function
int load_game() {
    FILE *fp = fopen(SAVE_FILE, "r");
    if (fp == NULL) {
        printf("No saved game found!\n");
        return 0;
    }

    fscanf(fp, " %49[^\n]", player_name);
    fscanf(fp, "%d %d %d %d %d", &player_hp, &player_atk, &potions, &has_sword, &position);

    for (int i = 0; i < NUM_ROOMS; i++) {
        fscanf(fp, "%d", &room_visited[i]);
    }
    fclose(fp);
    printf("Game Loaded Successfully!\n");
    return 1;
}

// Combat and other functions 
int start_combat(const char* enemy_name, int enemy_max_hp, int enemy_atk) {
    int enemy_hp = enemy_max_hp;
    printf("\n=== BATTLE: %s appears! ===\n\n", enemy_name);

    while (player_hp > 0 && enemy_hp > 0) {
        printf("Your HP: %d/%d    %s HP: %d    Potions: %d    Attack: %d\n\n",
               player_hp, player_max_hp, enemy_name, enemy_hp, potions, player_atk);

        printf("1. Attack\n");
        printf("2. Use Healing Potion\n");
        printf("Choice: ");

        int choice;
        scanf("%d", &choice);

        if (choice == 1) {
            int player_dmg = player_atk + (rand() % 6) - 2;
            if (player_dmg < 1) player_dmg = 1;
            enemy_hp -= player_dmg;
            printf("You strike for %d damage!\n\n", player_dmg);
        }
        else if (choice == 2) {
            if (potions > 0) {
                player_hp += 18;
                if (player_hp > player_max_hp) player_hp = player_max_hp;
                potions--;
                printf("You used a potion! +18 HP restored.\n\n");
            } else {
                printf("No potions left!\n\n");
            }
        }
        else {
            printf("Invalid choice! You attack anyway.\n\n");
            int player_dmg = player_atk + (rand() % 6) - 2;
            if (player_dmg < 1) player_dmg = 1;
            enemy_hp -= player_dmg;
            printf("You strike for %d damage!\n\n", player_dmg);
        }

        if (enemy_hp <= 0) break;

        int enemy_dmg = enemy_atk + (rand() % 5) - 2;
        if (enemy_dmg < 1) enemy_dmg = 1;
        player_hp -= enemy_dmg;
        printf("The %s hits you for %d damage!\n\n", enemy_name, enemy_dmg);
    }

    if (player_hp <= 0) {
        printf("You have been defeated by %s...\n", enemy_name);
        return 0;
    }

    printf("Victory! You defeated the %s!\n\n", enemy_name);
    return 1;
}

void automatic_pickup(int pos) {
    if (room_visited[pos] == 1) return;
    room_visited[pos] = 1;

    switch (pos) {
        case 2:
            printf("You found a Healing Potion in the echoes!\n");
            potions++;
            break;
        case 4:
            printf("You discovered an ancient Sword and a Healing Potion!\n");
            has_sword = 1;
            player_atk += 5;
            potions++;
            printf("Sword equipped! Attack +5\n");
            break;
    }
}

int main() {
    int choice;
    srand(time(NULL));

    // Start Menu
    while (1) {
        printf("\n=== Temple Explorer ===\n");
        printf("1. New Game\n");
        printf("2. Load Game\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\nEnter your Hero's Name: ");
            scanf(" %49[^\n]", player_name);
            printf("\nWelcome to the Game, %s!\n\n", player_name);
            break;
        }
        else if (choice == 2) {
            if (load_game()) {
                printf("Welcome back, %s!\n\n", player_name);
                break;
            } else {
                printf("Starting New Game...\n");
                break;
            }
        }
        else {
            printf("\nInvalid choice! Please try again.\n");
        }
    }

    while (1) {
        system("cls");

        printf("=== %s ===\n", rooms[position].name);
        printf("%s\n", rooms[position].description);
        display_room_art(position);

        automatic_pickup(position);

        printf("Health: %d/%d    Potions: %d    Attack: %d", 
               player_hp, player_max_hp, potions, player_atk);
        if (has_sword) printf(" (Sword Equipped)");
        printf("\nRoom %d of %d\n\n", position + 1, NUM_ROOMS);

        // Combat
        if (room_visited[position] == 1) {
            if (position == 1) {
                if (start_combat("Stone Guardian", 45, 11) == 0) break;
                room_visited[position] = 2;
            }
            else if (position == 3) {
                if (start_combat("Bridge Guardian", 40, 10) == 0) break;
                room_visited[position] = 2;
            }
            else if (position == 6) {
                if (start_combat("Temple Boss", 70, 15) == 0) break;
                room_visited[position] = 2;
                printf("Congratulations! You have defeated the Temple Boss!\n");
            }
        }

        // Menu
        printf("What do you do?\n");
        if (position < NUM_ROOMS - 1) printf("1. Go Forward\n");
        if (position > 0) printf("2. Go Back\n");
        printf("3. Save Game\n");
        printf("4. Quit\n");
        printf("Choice: ");

        scanf("%d", &choice);

        if (choice == 4) break;
        else if (choice == 3) save_game();
        else if (choice == 1 && position < NUM_ROOMS - 1) position++;
        else if (choice == 2 && position > 0) position--;
        else printf("\nInvalid choice!\n");

        if (player_hp <= 0) {
            printf("\n=== GAME OVER === You died from your injuries...\n");
            break;
        }
    }

    printf("\n=== Thanks for playing, %s! ===\n", player_name);
    return 0;
}