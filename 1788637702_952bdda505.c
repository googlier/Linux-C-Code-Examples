#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 100

static int* singletonInstance = NULL;

int* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(sizeof(int) * MAX_SIZE);
        if (singletonInstance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < MAX_SIZE; i++) {
            singletonInstance[i] = rand() % 100;
        }
    }
    return singletonInstance;
}

void freeInstance() {
    if (singletonInstance != NULL) {
        free(singletonInstance);
        singletonInstance = NULL;
    }
}

int main() {
    srand(time(0));
    int* instance = getInstance();
    printf("Singleton instance created\n");
    printf("First 10 elements: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", instance[i]);
    }
    printf("\n");
    freeInstance();
    printf("Singleton instance freed\n");
    return 0;
}