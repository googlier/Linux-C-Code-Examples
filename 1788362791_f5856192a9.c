#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    printf("Guess the number between 0 and 99!\n");

    while (1) {
        int guess;
        printf("Enter your guess: ");
        scanf("%d", &guess);

        if (guess == num) {
            printf("Congratulations! You guessed it!\n");
            break;
        } else if (guess < num) {
            printf("Too low, try again.\n");
        } else {
            printf("Too high, try again.\n");
        }
    }

    return 0;
}