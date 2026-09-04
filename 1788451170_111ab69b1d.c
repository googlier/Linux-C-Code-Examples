#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;

    printf("I'm thinking of a number between 1 and 100. Try to guess it!\n");
    int guess, attempts = 0;
    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;
        if (guess == n) {
            printf("Congratulations! You guessed the number in %d attempts!\n", attempts);
            break;
        } else if (guess < n) {
            printf("Too low! Try again.\n");
        } else {
            printf("Too high! Try again.\n");
        }
    }
    return 0;
}