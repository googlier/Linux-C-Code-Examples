#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    int count = 0;
    int guess;

    printf("Guess a number between 1 and 100: ");

    while (1) {
        scanf("%d", &guess);
        count++;

        if (guess == n) {
            printf("Congratulations! You guessed the number in %d attempts.\n", count);
            break;
        } else if (guess < n) {
            printf("Too low! Try again.\n");
        } else {
            printf("Too high! Try again.\n");
        }
    }

    return 0;
}