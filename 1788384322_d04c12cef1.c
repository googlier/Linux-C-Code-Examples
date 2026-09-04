#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int *array;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->array = (int*)malloc(SIZE * sizeof(int));
        srand(time(NULL));
        for(int i = 0; i < SIZE; i++) {
            instance->array[i] = rand() % 100;
        }
    }
    return instance;
}

void display() {
    Singleton* instance = getInstance();
    printf("Random numbers: ");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
}

int main() {
    display();
    return 0;
}