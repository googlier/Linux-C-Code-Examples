#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;
    printf("Guess the number between 1 and 100: ");
    int guess, attempts = 0;
    while (1) {
        scanf("%d", &guess);
        attempts++;
        if (guess == n) {
            printf("Congratulations! You guessed the number in %d attempts.\n", attempts);
            break;
        } else if (guess < n) {
            printf("Try higher.\n");
        } else {
            printf("Try lower.\n");
        }
    }
    return 0;
}