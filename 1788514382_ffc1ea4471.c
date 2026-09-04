#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    int count = 0, guess;

    printf("Guess a number between 1 and 100\n");

    do {
        scanf("%d", &guess);
        count++;

        if (guess < n)
            printf("Too low, try again\n");
        else if (guess > n)
            printf("Too high, try again\n");
        else
            printf("Congratulations! You guessed the number in %d attempts\n", count);
    } while (guess != n);

    return 0;
}