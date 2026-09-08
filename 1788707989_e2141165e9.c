#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 100 + 1;

    printf("Guess the number between 1 and 100:\n");

    int guess, attempts = 0;
    do {
        scanf("%d", &guess);
        attempts++;

        if (guess < num) {
            printf("Too low! Try again.\n");
        } else if (guess > num) {
            printf("Too high! Try again.\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
        }
    } while (guess != num);

    return 0;
}