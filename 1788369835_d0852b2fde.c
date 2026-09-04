#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 100 + 1;
    printf("Guess a number between 1 and 100\n");

    while (1) {
        int guess;
        printf("Enter your guess: ");
        scanf("%d", &guess);

        if (guess == num) {
            printf("Congratulations! You guessed the number.\n");
            break;
        } else if (guess < num) {
            printf("Try again! The number is higher.\n");
        } else {
            printf("Try again! The number is lower.\n");
        }
    }

    return 0;
}