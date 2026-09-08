#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(NULL));
    int num = rand() % MAX;
    int guess, attempts = 0;
    char input[20];

    printf("Guess a number between 0 and %d\n", MAX-1);

    do {
        printf("Enter your guess: ");
        fgets(input, sizeof(input), stdin);
        guess = atoi(input);

        attempts++;

        if (guess < num) {
            printf("Too low!\n");
        } else if (guess > num) {
            printf("Too high!\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
        }
    } while (guess != num);

    return 0;
}