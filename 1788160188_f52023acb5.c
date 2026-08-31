#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int num = rand() % 100;
    int guess, attempts = 0;

    printf("Welcome to the Guessing Game!\n");
    printf("I have a number between 0 and 99.\n");

    while (1) {
        attempts++;
        printf("Enter your guess: ");
        scanf("%d", &guess);

        if (guess == num) {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        } else if (guess < num) {
            printf("Too low! Try again.\n");
        } else {
            printf("Too high! Try again.\n");
        }
    }

    return 0;
}