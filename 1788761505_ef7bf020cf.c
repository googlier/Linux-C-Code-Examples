#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* SingletonGetInstance();

typedef struct {
    int data[SIZE];
} Singleton;

Singleton* instance = NULL;

void* SingletonGetInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

int main() {
    void* ptr = SingletonGetInstance();
    Singleton* singleton = (Singleton*)ptr;
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", singleton->data[i]);
    }
    return 0;
}