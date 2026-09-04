#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int num = rand() % 100 + 1;
    int guess, attempts = 0;

    while (1) {
        printf("Guess the number between 1 and 100: ");
        scanf("%d", &guess);
        attempts++;

        if (guess == num) {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        } else if (guess < num) {
            printf("Try again! The number is higher.\n");
        } else {
            printf("Try again! The number is lower.\n");
        }
    }

    return 0;
}