#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1;
    printf("Guess the number between 1 and 100\n");
    while (1) {
        int guess;
        scanf("%d", &guess);
        if (guess < n) {
            printf("Too low\n");
        } else if (guess > n) {
            printf("Too high\n");
        } else {
            printf("Correct!\n");
            break;
        }
    }
    return 0;
}