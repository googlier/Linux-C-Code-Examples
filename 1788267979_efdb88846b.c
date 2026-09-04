#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;

    printf("Guess the number between 1 and 100\n");

    int guess, attempts = 0;
    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess < n) {
            printf("Too low, try again.\n");
        } else if (guess > n) {
            printf("Too high, try again.\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        }
    }

    return 0;
}