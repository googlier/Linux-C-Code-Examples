#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int value;
    int *data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Value: %d\n", singleton->value);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Data[%d]: %d\n", i, singleton->data[i]);
    }
    return 0;
}