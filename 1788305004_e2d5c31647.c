#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
    int index;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if(instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        instance.size = SIZE;
        instance.index = 0;
        for(int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

int getNumber() {
    Singleton *singleton = getInstance();
    if(singleton->index >= singleton->size) {
        singleton->index = 0;
    }
    return singleton->data[singleton->index++];
}

int main() {
    srand(time(NULL));
    for(int i = 0; i < 15; i++) {
        printf("%d\n", getNumber());
    }
    return 0;
}