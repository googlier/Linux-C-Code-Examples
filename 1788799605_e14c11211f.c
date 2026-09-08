#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    printf("Guess the number between 1 and 100: ");
    int guess;
    while (1) {
        scanf("%d", &guess);
        if (guess < n) {
            printf("Too low, try again: ");
        } else if (guess > n) {
            printf("Too high, try again: ");
        } else {
            printf("Congratulations! You guessed the number.\n");
            break;
        }
    }
    return 0;
}