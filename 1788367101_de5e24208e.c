#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int random_number = rand() % 100;
    int guess;
    int attempts = 0;

    printf("Guess the number between 0 and 99:\n");

    while (1) {
        scanf("%d", &guess);
        attempts++;

        if (guess < random_number) {
            printf("Too low! Try again.\n");
        } else if (guess > random_number) {
            printf("Too high! Try again.\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts!\n", attempts);
            break;
        }
    }

    return 0;
}