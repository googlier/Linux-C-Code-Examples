#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    printf("Guess a number between 1 and 10: ");
    int guess;
    do {
        scanf("%d", &guess);
        if (guess < n) {
            printf("Too low! Try again: ");
        } else if (guess > n) {
            printf("Too high! Try again: ");
        } else {
            printf("Congratulations! You guessed it!\n");
        }
    } while (guess != n);
    return 0;
}