#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 100 + 1;
    int guess, attempts = 0;

    printf("Guess a number between 1 and 100\n");

    while (1) {
        attempts++;
        printf("Enter your guess: ");
        scanf("%d", &guess);

        if (guess == num) {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        } else if (guess < num) {
            printf("Too low, try again.\n");
        } else {
            printf("Too high, try again.\n");
        }
    }

    return 0;
}