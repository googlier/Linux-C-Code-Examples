#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static int* instance = NULL;

// Singleton function
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    int* num1 = getInstance();
    int* num2 = getInstance();

    printf("Number 1: %d\n", *num1);
    printf("Number 2: %d\n", *num2);

    if (*num1 == *num2) {
        printf("Both numbers are the same\n");
    } else {
        printf("Numbers are different\n");
    }

    free(instance);

    return 0;
}