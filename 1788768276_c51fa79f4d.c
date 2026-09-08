#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int num = rand() % 100 + 1;

    printf("Guess a number between 1 and 100: ");
    int guess, attempts = 0;
    do {
        scanf("%d", &guess);
        attempts++;
        if (guess > num) {
            printf("Too high!\n");
        } else if (guess < num) {
            printf("Too low!\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
        }
    } while (guess != num);

    return 0;
}