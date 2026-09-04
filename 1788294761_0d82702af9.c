#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int getRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(NULL));
    int n = getRandomNumber(1, 100);
    printf("Guess the number between 1 and 100!\n");
    int guess, attempts = 0;
    while (1) {
        attempts++;
        printf("Enter your guess: ");
        scanf("%d", &guess);
        if (guess == n) {
            printf("Congratulations! You guessed the number in %d attempts!\n", attempts);
            break;
        } else if (guess < n) {
            printf("Too low, try again!\n");
        } else {
            printf("Too high, try again!\n");
        }
    }
    return 0;
}