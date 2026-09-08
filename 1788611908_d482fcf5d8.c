#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Create a program that generates a random number and allows the user to guess it. The program should ensure that only one instance of the game exists.

#define MAX_NUMBER 100

typedef struct {
    int number;
    int attempts;
} Game;

Game* Game_getInstance() {
    static Game instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(0));
        instance.number = rand() % MAX_NUMBER + 1;
        instance.attempts = 0;
        initialized = 1;
    }
    return &instance;
}

int main() {
    Game* game = Game_getInstance();
    int guess;
    while (1) {
        printf("Guess a number between 1 and %d: ", MAX_NUMBER);
        scanf("%d", &guess);
        game->attempts++;
        if (guess == game->number) {
            printf("Congratulations! You guessed the number in %d attempts.\n", game->attempts);
            break;
        } else if (guess < game->number) {
            printf("Too low!\n");
        } else {
            printf("Too high!\n");
        }
    }
    return 0;
}