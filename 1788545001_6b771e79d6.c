#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main() {
    srand(time(0));
    int num = rand() % MAX_NUM + 1;

    printf("Guess a number between 1 and %d\n", MAX_NUM);

    int guess;
    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);

        if (guess == num) {
            printf("Congratulations! You guessed the number.\n");
            break;
        } else if (guess < num) {
            printf("Too low, try again.\n");
        } else {
            printf("Too high, try again.\n");
        }
    }

    return 0;
}