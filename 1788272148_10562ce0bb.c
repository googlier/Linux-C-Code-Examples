#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 2;

    if (choice == 0) {
        // Strategy Pattern
        int x = rand() % 100;
        int y = rand() % 100;

        printf("Using Strategy Pattern\n");
        if (x > y) {
            printf("Result: %d is greater than %d\n", x, y);
        } else if (x < y) {
            printf("Result: %d is less than %d\n", x, y);
        } else {
            printf("Result: %d is equal to %d\n", x, y);
        }
    } else {
        // Singleton Pattern
        static int instance = 0;
        if (instance == 0) {
            instance = 1;
            printf("Using Singleton Pattern\n");
            printf("Instance created\n");
        } else {
            printf("Using Singleton Pattern\n");
            printf("Instance already created\n");
        }
    }

    return 0;
}