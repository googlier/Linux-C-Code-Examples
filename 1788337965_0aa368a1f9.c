#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(MAX * sizeof(int));
        instance->size = 0;
        for (int i = 0; i < MAX; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

void displayData() {
    Singleton *instance = getInstance();
    printf("Data: ");
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    displayData();
    return 0;
}