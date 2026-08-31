```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int main() {
    srand(time(NULL));
    int num = rand() % (MAX_NUM + 1);

    printf("Guess the number between 0 and %d\n", MAX_NUM);

    int guess;
    int attempts = 0;

    while (1) {
        printf("Enter your guess: ");
        scanf("%d", &guess);

        attempts++;

        if (guess < num) {
            printf("Too low!\n");
        } else if (guess > num) {
            printf("Too high!\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        }
    }

    return 0;
}
```