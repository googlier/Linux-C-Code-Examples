#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    printf("Guess a number between 0 and 99: ");
    int guess;
    scanf("%d", &guess);
    while (guess != num) {
        if (guess < num) {
            printf("Too low! Guess again: ");
        } else {
            printf("Too high! Guess again: ");
        }
        scanf("%d", &guess);
    }
    printf("Congratulations! You guessed the number.\n");
    return 0;
}