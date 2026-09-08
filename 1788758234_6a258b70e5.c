#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;
    int guess, attempts = 0;
    int min = 1, max = 100;

    while (1) {
        attempts++;
        printf("Guess a number between %d and %d: ", min, max);
        scanf("%d", &guess);

        if (guess < min || guess > max) {
            printf("Guess out of range. Try again.\n");
            continue;
        }

        if (guess < n) {
            min = guess + 1;
            printf("Too low. Try again.\n");
        } else if (guess > n) {
            max = guess - 1;
            printf("Too high. Try again.\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        }
    }

    return 0;
}