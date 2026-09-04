#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;

    printf("I'm thinking of a number between 1 and 100. Can you guess it?\n");
    int guess;
    int attempts = 0;

    do {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess < n) {
            printf("Too low!\n");
        } else if (guess > n) {
            printf("Too high!\n");
        } else {
            printf("Congratulations! You guessed it in %d attempts!\n", attempts);
        }
    } while (guess != n);

    return 0;
}