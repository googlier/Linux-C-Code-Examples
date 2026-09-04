#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    printf("Guess the number between 0 and 99: ");
    int guess;
    while (1) {
        scanf("%d", &guess);
        if (guess == num) {
            printf("Congratulations! You guessed it!\n");
            break;
        } else if (guess < num) {
            printf("Too low! Try again.\n");
        } else {
            printf("Too high! Try again.\n");
        }
    }
    return 0;
}