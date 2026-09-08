#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(NULL));
    int n = rand() % MAX + 1;

    printf("I am thinking of a number between 1 and %d. Can you guess it?\n", MAX);

    int guess, attempts = 0;
    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess < n) {
            printf("Too low. Try again.\n");
        } else if (guess > n) {
            printf("Too high. Try again.\n");
        } else {
            printf("Congratulations! You guessed it in %d attempts.\n", attempts);
            break;
        }
    }

    return 0;
}