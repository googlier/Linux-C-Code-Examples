#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int num = rand() % 100 + 1;
    printf("Guess the number between 1 and 100\n");
    int guess;
    while (1) {
        scanf("%d", &guess);
        if (guess == num) {
            printf("Congratulations! You guessed the number\n");
            break;
        } else if (guess < num) {
            printf("Too low, try again\n");
        } else {
            printf("Too high, try again\n");
        }
    }
    return 0;
}