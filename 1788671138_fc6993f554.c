#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data;
    int *values;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.values == NULL) {
        instance.values = (int*)malloc(MAX * sizeof(int));
        for (int i = 0; i < MAX; i++) {
            instance.values[i] = rand() % 100;
        }
    }
    return &instance;
}

void printValues() {
    Singleton* instance = getInstance();
    for (int i = 0; i < MAX; i++) {
        printf("%d ", instance->values[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    printValues();
    return 0;
}