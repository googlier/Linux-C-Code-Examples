#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} SingletonArray;

static SingletonArray* instance = NULL;

SingletonArray* getInstance() {
    if (instance == NULL) {
        instance = (SingletonArray*)malloc(sizeof(SingletonArray));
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

void displayData() {
    SingletonArray* array = getInstance();
    if (array != NULL) {
        printf("Data: ");
        for (int i = 0; i < array->size; i++) {
            printf("%d ", array->data[i]);
        }
        printf("\n");
    }
}

int main() {
    displayData();
    return 0;
}