#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    printf("Guess a number between 0 and 99:\n");

    while (1) {
        int guess;
        scanf("%d", &guess);

        if (guess < num) {
            printf("Too low!\n");
        } else if (guess > num) {
            printf("Too high!\n");
        } else {
            printf("Congratulations! You guessed the number.\n");
            break;
        }
    }

    return 0;
}