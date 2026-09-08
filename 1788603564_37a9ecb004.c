#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    printf("Guess a number between 1 and 100\n");
    int guess;
    int attempts = 0;
    while (1) {
        scanf("%d", &guess);
        attempts++;
        if (guess == n) {
            printf("Congratulations! You guessed the number in %d attempts\n", attempts);
            break;
        } else if (guess < n) {
            printf("Try a higher number\n");
        } else {
            printf("Try a lower number\n");
        }
    }
    return 0;
}