#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    int guess, attempts = 0;
    printf("Guess a number between 1 and 10: ");
    do {
        scanf("%d", &guess);
        attempts++;
        if (guess < n) {
            printf("Too low, try again: ");
        } else if (guess > n) {
            printf("Too high, try again: ");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
        }
    } while (guess != n);
    return 0;
}