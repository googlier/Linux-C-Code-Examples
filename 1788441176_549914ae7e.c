#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 3;
    int number = rand() % 100;

    if (choice == 0) {
        printf("Guess the number between 1 and 100:\n");
        int guess;
        while (1) {
            scanf("%d", &guess);
            if (guess == number) {
                printf("Congratulations! You guessed it!\n");
                break;
            } else if (guess < number) {
                printf("Too low, try again.\n");
            } else {
                printf("Too high, try again.\n");
            }
        }
    } else if (choice == 1) {
        printf("Fibonacci sequence up to %d:\n", number);
        int a = 0, b = 1;
        while (a <= number) {
            printf("%d ", a);
            int temp = a + b;
            a = b;
            b = temp;
        }
        printf("\n");
    } else {
        printf("Prime numbers up to %d:\n", number);
        for (int i = 2; i <= number; i++) {
            int is_prime = 1;
            for (int j = 2; j < i; j++) {
                if (i % j == 0) {
                    is_prime = 0;
                    break;
                }
            }
            if (is_prime) {
                printf("%d ", i);
            }
        }
        printf("\n");
    }

    return 0;
}