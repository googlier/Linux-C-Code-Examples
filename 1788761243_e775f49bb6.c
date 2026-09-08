#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    printf("Guess a number between 1 and 10: ");
    int guess, attempts = 0;
    while ((guess = rand() % 10 + 1) != n) {
        attempts++;
    }
    printf("You guessed the number in %d attempts!\n", attempts);
    return 0;
}