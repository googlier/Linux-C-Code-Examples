#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    int guess, attempts = 0;
    printf("Guess a number between 1 and 100\n");

    while (1) {
        scanf("%d", &guess);
        attempts++;

        if (guess < n) {
            printf("Too low, try again\n");
        } else if (guess > n) {
            printf("Too high, try again\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts\n", attempts);
            break;
        }
    }

    return 0;
}