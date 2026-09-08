#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int number = rand() % 100;
    printf("Guess a number between 0 and 99: ");
    int guess;
    while (1) {
        scanf("%d", &guess);
        if (guess == number) {
            printf("Congratulations! You guessed the number.\n");
            break;
        } else if (guess < number) {
            printf("Too low. Try again.\n");
        } else {
            printf("Too high. Try again.\n");
        }
    }
    return 0;
}