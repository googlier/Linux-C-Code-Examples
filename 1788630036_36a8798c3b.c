#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    int attempts = 0;

    printf("Guess a number between 1 and 100\n");

    while (1) {
        int guess;
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess < n) {
            printf("Too low!\n");
        } else if (guess > n) {
            printf("Too high!\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        }
    }

    return 0;
}