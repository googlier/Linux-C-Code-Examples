#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    printf("Guess the number between 1 and 100\n");
    int guess;
    int attempts = 0;
    while (1) {
        attempts++;
        scanf("%d", &guess);
        if (guess < n) {
            printf("Too low, try again\n");
        } else if (guess > n) {
            printf("Too high, try again\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts\n", attempts);
            break;
        }
    }
    return 0;
}