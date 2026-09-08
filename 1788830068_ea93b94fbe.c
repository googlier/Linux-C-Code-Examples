#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    int guess, attempts = 0;
    int high = 100, low = 1;

    printf("Guess a number between 1 and 100!\n");

    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess < low || guess > high) {
            printf("Invalid guess! Please enter a number between 1 and 100.\n");
            continue;
        }

        if (guess < n) {
            low = guess + 1;
            printf("Too low! Try again.\n");
        } else if (guess > n) {
            high = guess - 1;
            printf("Too high! Try again.\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        }
    }

    return 0;
}