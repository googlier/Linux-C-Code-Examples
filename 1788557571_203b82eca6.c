#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        *instance = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Singleton Usage
int main() {
    srand(time(NULL));

    int* num1 = getInstance();
    printf("Number 1: %d\n", *num1);

    int* num2 = getInstance();
    printf("Number 2: %d\n", *num2);

    if (num1 != num2) {
        printf("Singleton instance is not working correctly\n");
    } else {
        printf("Singleton instance is working correctly\n");
    }

    freeInstance();

    return 0;
}