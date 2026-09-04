#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    printf("Guess a number between 1 and 10: ");
    int guess;
    while (1) {
        scanf("%d", &guess);
        if (guess == n) {
            printf("Congratulations! You guessed it!\n");
            break;
        } else if (guess < n) {
            printf("Too low. Try again.\n");
        } else {
            printf("Too high. Try again.\n");
        }
    }
    return 0;
}