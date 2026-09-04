#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton *instance = NULL

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->size = 0;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

int getElement(int index) {
    Singleton* instance = getInstance();
    if (instance != NULL && index >= 0 && index < instance->size) {
        return instance->data[index];
    }
    return -1;
}

int main() {
    printf("%d\n", getElement(50));
    return 0;
}