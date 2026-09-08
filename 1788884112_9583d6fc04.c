#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    int guess = 0, attempts = 0;
    while (guess != n) {
        printf("Guess a number between 1 and 100: ");
        scanf("%d", &guess);
        attempts++;
        if (guess < n) printf("Too low!\n");
        else if (guess > n) printf("Too high!\n");
        else printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
    }
    return 0;
}