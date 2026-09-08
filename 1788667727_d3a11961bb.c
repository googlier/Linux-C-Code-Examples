#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main() {
    srand(time(NULL));
    int number = rand() % MAX_NUM;
    int guess, attempts = 0;

    while (1) {
        printf("Guess a number between 0 and %d: ", MAX_NUM);
        scanf("%d", &guess);
        attempts++;

        if (guess == number) {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        } else if (guess < number) {
            printf("Too low!\n");
        } else {
            printf("Too high!\n");
        }
    }

    return 0;
}