#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;

    printf("Guess a number between 1 and 100: ");
    int guess;
    scanf("%d", &guess);

    while (guess != n) {
        if (guess < n) {
            printf("Too low, try again: ");
        } else {
            printf("Too high, try again: ");
        }
        scanf("%d", &guess);
    }

    printf("Congratulations! You guessed the number %d correctly.\n", n);
    return 0;
}