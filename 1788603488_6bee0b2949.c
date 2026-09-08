#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3;
    int num1 = rand() % 100;
    int num2 = rand() % 100;

    switch (choice) {
        case 0: // Addition
            printf("Addition: %d + %d = %d\n", num1, num2, num1 + num2);
            break;
        case 1: // Subtraction
            printf("Subtraction: %d - %d = %d\n", num1, num2, num1 - num2);
            break;
        case 2: // Multiplication
            printf("Multiplication: %d * %d = %d\n", num1, num2, num1 * num2);
            break;
    }

    return 0;
}