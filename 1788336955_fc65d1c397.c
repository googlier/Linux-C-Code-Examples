#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    int guess, attempts = 0;

    printf("Guess the number between 1 and %d\n", MAX);

    do {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess > n) {
            printf("Too high! Try again.\n");
        } else if (guess < n) {
            printf("Too low! Try again.\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
        }
    } while (guess != n);

    return 0;
}