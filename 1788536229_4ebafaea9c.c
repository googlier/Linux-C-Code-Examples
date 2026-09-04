#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;

    printf("Guess the number between 1 and 100\n");
    int guess;
    int attempts = 0;
    int found = 0;

    while (!found) {
        scanf("%d", &guess);
        attempts++;
        if (guess == n) {
            printf("Congratulations! You guessed it in %d attempts.\n", attempts);
            found = 1;
        } else if (guess < n) {
            printf("Too low. Try again.\n");
        } else {
            printf("Too high. Try again.\n");
        }
    }

    return 0;
}