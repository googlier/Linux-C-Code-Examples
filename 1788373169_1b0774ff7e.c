#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

int main() {
    srand(time(NULL));
    int random_value = rand() % MAX_VALUE;
    int guess, attempts = 0;

    printf("Guess the number between 0 and %d\n", MAX_VALUE);

    do {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess < random_value) {
            printf("Too low!\n");
        } else if (guess > random_value) {
            printf("Too high!\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts!\n", attempts);
        }
    } while (guess != random_value);

    return 0;
}