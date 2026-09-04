#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    printf("Guess the number between 1 and 100: ");
    int guess, attempts = 0;
    do {
        scanf("%d", &guess);
        attempts++;
        if (guess > n) {
            printf("Too high! Try again.\n");
        } else if (guess < n) {
            printf("Too low! Try again.\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
        }
    } while (guess != n);
    return 0;
}