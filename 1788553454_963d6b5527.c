#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

int main() {
    Singleton *singleton = getInstance();
    printf("Random numbers in array:\n");
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
    return 0;
}