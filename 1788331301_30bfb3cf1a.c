#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;
    int attempts = 0;
    int guess;

    printf("Guess a number between 1 and 100\n");

    while (1) {
        attempts++;
        printf("Enter your guess: ");
        scanf("%d", &guess);

        if (guess < n) {
            printf("Too low! Try again.\n");
        } else if (guess > n) {
            printf("Too high! Try again.\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        }
    }

    return 0;
}