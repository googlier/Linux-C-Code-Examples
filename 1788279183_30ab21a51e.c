#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100;
    printf("Guess a number between 1 and 100: ");
    int guess;
    while (1) {
        scanf("%d", &guess);
        if (guess > n) {
            printf("Too high!\n");
        } else if (guess < n) {
            printf("Too low!\n");
        } else {
            printf("Congratulations! You guessed it.\n");
            break;
        }
    }
    return 0;
}