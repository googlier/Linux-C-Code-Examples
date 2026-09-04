#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main() {
    srand(time(0));
    int num = rand() % MAX_NUM + 1;
    int guess;

    printf("Guess the number between 1 and %d\n", MAX_NUM);

    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);

        if (guess < num) {
            printf("Too low!\n");
        } else if (guess > num) {
            printf("Too high!\n");
        } else {
            printf("Congratulations! You guessed the number %d\n", num);
            break;
        }
    }

    return 0;
}