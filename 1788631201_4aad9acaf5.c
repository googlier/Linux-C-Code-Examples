#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    printf("Guess a number between 1 and 100\n");
    int guess;
    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        if (guess == n) {
            printf("Congratulations! You guessed the number.\n");
            break;
        } else if (guess < n) {
            printf("Try again! The number is higher.\n");
        } else {
            printf("Try again! The number is lower.\n");
        }
    }
    return 0;
}