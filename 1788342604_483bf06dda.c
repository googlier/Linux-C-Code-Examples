#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int number = rand() % 100 + 1;
    printf("Guess the number between 1 and 100\n");

    while (1) {
        int guess;
        scanf("%d", &guess);
        if (guess > number) {
            printf("Too high\n");
        } else if (guess < number) {
            printf("Too low\n");
        } else {
            printf("Congratulations! You guessed the number\n");
            break;
        }
    }

    return 0;
}