#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    printf("Guess a number between 1 and 10\n");
    int guess;
    int attempts = 0;
    while (1) {
        scanf("%d", &guess);
        attempts++;
        if (guess == n) {
            printf("Congratulations! You guessed it in %d attempts\n", attempts);
            break;
        } else if (guess < n) {
            printf("Too low, try again\n");
        } else {
            printf("Too high, try again\n");
        }
    }
    return 0;
}