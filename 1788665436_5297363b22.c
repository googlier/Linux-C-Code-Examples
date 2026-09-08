#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        // Strategy Pattern
        int operation = rand() % 3;
        int num1 = rand() % 100;
        int num2 = rand() % 100;

        if (operation == 0) {
            printf("%d + %d = %d\n", num1, num2, num1 + num2);
        } else if (operation == 1) {
            printf("%d - %d = %d\n", num1, num2, num1 - num2);
        } else {
            printf("%d * %d = %d\n", num1, num2, num1 * num2);
        }
    } else {
        // Factory Pattern
        int shape = rand() % 2;
        int size = rand() % 10;

        if (shape == 0) {
            printf("Circle with size %d\n", size);
        } else {
            printf("Square with size %d\n", size);
        }
    }

    return 0;
}