#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    printf("Guess the number between 1 and 10\n");
    int guess;
    do {
        scanf("%d", &guess);
        if (guess > n) printf("Too high!\n");
        else if (guess < n) printf("Too low!\n");
    } while (guess != n);
    printf("Congratulations! You guessed the number\n");
    return 0;
}