#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main() {
    srand(time(0));
    int secret = rand() % MAX_NUM + 1;
    int guess;
    int attempts = 0;

    printf("Welcome to the Guess the Number game!\n");
    printf("I have selected a number between 1 and %d.\n", MAX_NUM);

    do {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess < secret) {
            printf("Too low! Try again.\n");
        } else if (guess > secret) {
            printf("Too high! Try again.\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts!\n", attempts);
        }
    } while (guess != secret);

    return 0;
}