#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;

    printf("Guess a number between 1 and 100\n");

    int guess, attempts = 0;
    while (1) {
        attempts++;
        printf("Enter your guess: ");
        scanf("%d", &guess);

        if (guess == n) {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        } else if (guess < n) {
            printf("Too low!\n");
        } else {
            printf("Too high!\n");
        }
    }

    return 0;
}