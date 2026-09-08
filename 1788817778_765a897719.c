#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        if (instance.data == NULL) {
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
        initialized = 1;
    }
    return &instance;
}

void printData() {
    Singleton *singleton = getInstance();
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    printData();
    return 0;
}