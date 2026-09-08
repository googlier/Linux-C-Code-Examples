#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3;
    int num1 = rand() % 100 + 1;
    int num2 = rand() % 100 + 1;

    if (choice == 0) {
        // Observer Pattern
        printf("Observer Pattern\n");
        int *value = (int *)malloc(sizeof(int));
        *value = num1;
        printf("Value: %d\n", *value);

        *value = num2;
        printf("Updated Value: %d\n", *value);

        free(value);
    } else if (choice == 1) {
        // Singleton Pattern
        printf("Singleton Pattern\n");
        static int *instance = NULL;
        if (instance == NULL) {
            instance = (int *)malloc(sizeof(int));
            *instance = num1;
        }
        printf("Instance Value: %d\n", *instance);
    } else {
        // Factory Pattern
        printf("Factory Pattern\n");
        int (*func)();
        if (num1 > num2) {
            func = &num1;
        } else {
            func = &num2;
        }
        printf("Factory Value: %d\n", (*func));
    }

    return 0;
}