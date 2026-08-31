```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

int main() {
    srand(time(0));
    int number = rand() % MAX_VALUE;

    printf("Guess the number between 0 and %d\n", MAX_VALUE - 1);

    int guess;
    while (1) {
        printf("Enter your guess: ");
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
```