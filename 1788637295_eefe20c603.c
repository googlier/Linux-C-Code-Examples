#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int num = rand() % 100 + 1;
    printf("Guess a number between 1 and 100: ");
    int guess;
    do {
        scanf("%d", &guess);
        if (guess < num) {
            printf("Too low! Try again.\n");
        } else if (guess > num) {
            printf("Too high! Try again.\n");
        } else {
            printf("Congratulations! You guessed the number.\n");
        }
    } while (guess != num);
    return 0;
}