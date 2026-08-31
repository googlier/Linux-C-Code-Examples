#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    printf("Guess a number between 1 and 10\n");
    int guess;
    do {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        if (guess < n) {
            printf("Too low!\n");
        } else if (guess > n) {
            printf("Too high!\n");
        }
    } while (guess != n);
    printf("Congratulations! You guessed the number %d\n", n);
    return 0;
}