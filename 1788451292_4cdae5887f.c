#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;
    int a, b = 0, c = 1;

    printf("Guess a number between 1 and 100: ");

    while (1) {
        scanf("%d", &a);
        if (a > n) {
            printf("Too high!\n");
        } else if (a < n) {
            printf("Too low!\n");
        } else {
            printf("Congratulations! You guessed the number in %d attempts.\n", b + 1);
            break;
        }
        b++;
        c = a;
    }

    return 0;
}