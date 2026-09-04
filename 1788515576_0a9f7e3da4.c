#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;

    printf("Guess a number between 1 and 100: ");
    int guess;
    scanf("%d", &guess);

    while (guess != random_number) {
        if (guess > random_number) {
            printf("Too high! Try again: ");
        } else {
            printf("Too low! Try again: ");
        }
        scanf("%d", &guess);
    }

    printf("Congratulations! You guessed the number %d\n", random_number);

    return 0;
}