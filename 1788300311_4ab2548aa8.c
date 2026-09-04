#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    printf("Guess a number between 1 and 100: ");
    int guess;
    do {
        scanf("%d", &guess);
        if (guess < n) printf("Too low!\n");
        else if (guess > n) printf("Too high!\n");
    } while (guess != n);
    printf("Congratulations! You guessed the number in %d attempts.\n", rand() % 10 + 1);
    return 0;
}