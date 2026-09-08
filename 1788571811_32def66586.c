#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;

    printf("Guess the number between 1 and 100\n");

    int guess, attempts = 0;
    while (1) {
        attempts++;
        printf("Enter your guess: ");
        scanf("%d", &guess);

        if (guess < random_number) {
            printf("Too low!\n");
        } else if (guess > random_number) {
            printf("Too high!\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts\n", attempts);
            break;
        }
    }

    return 0;
}