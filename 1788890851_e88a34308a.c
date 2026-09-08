#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;

    printf("Guess a number between 1 and 10: ");
    int guess;
    scanf("%d", &guess);

    if (guess == n) {
        printf("Congratulations! You guessed the number.\n");
    } else {
        printf("Sorry, the number was %d.\n", n);
    }

    return 0;
}