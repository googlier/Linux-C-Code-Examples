#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;
    printf("Guess the number between 1 and 100\n");
    int guess;
    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        if (guess == n) {
            printf("Congratulations! You guessed the number\n");
            break;
        } else if (guess < n) {
            printf("Too low!\n");
        } else {
            printf("Too high!\n");
        }
    }
    return 0;
}