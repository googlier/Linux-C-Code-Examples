#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.size == 0) {
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    return 0;
}