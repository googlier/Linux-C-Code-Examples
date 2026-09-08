#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;
    int guess;
    int attempts = 0;

    printf("Guess the number between 1 and 100!\n");

    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess == n) {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        } else if (guess < n) {
            printf("Try again! The number is higher.\n");
        } else {
            printf("Try again! The number is lower.\n");
        }
    }

    return 0;
}