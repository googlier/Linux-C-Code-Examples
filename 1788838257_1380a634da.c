#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Create a program that generates a random number and allows the user to guess it.
// The program should ensure that only one instance of the game is running at a time.

typedef struct {
    int secretNumber;
    int attempts;
    int guessed;
} NumberGame;

NumberGame* getInstance() {
    static NumberGame instance;
    if (instance.secretNumber == 0) {
        srand(time(NULL));
        instance.secretNumber = rand() % 100 + 1;
        instance.attempts = 0;
        instance.guessed = 0;
    }
    return &instance;
}

void playGame() {
    NumberGame* game = getInstance();
    int guess;
    printf("Guess the secret number between 1 and 100:\n");

    while (!game->guessed) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        game->attempts++;

        if (guess == game->secretNumber) {
            printf("Congratulations! You guessed the number in %d attempts!\n", game->attempts);
            game->guessed = 1;
        } else if (guess < game->secretNumber) {
            printf("Too low! Try again.\n");
        } else {
            printf("Too high! Try again.\n");
        }
    }
}

int main() {
    playGame();
    return 0;
}