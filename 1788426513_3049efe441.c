#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 100 + 1;
    printf("Guess the number between 1 and 100\n");
    int guess;
    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        if (guess == num) {
            printf("Congratulations! You guessed the number.\n");
            break;
        } else if (guess < num) {
            printf("Too low. Try again.\n");
        } else {
            printf("Too high. Try again.\n");
        }
    }
    return 0;
}