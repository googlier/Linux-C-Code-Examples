#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int data;
    int *arr;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->arr = (int*) malloc(MAX_NUM * sizeof(int));
        instance->size = 0;
        srand(time(NULL));
        for (int i = 0; i < MAX_NUM; i++) {
            instance->arr[i] = rand() % 1000;
        }
    }
    return instance;
}

int main() {
    Singleton *singleton = getInstance();
    printf("Random number: %d\n", singleton->arr[rand() % MAX_NUM]);
    return 0;
}