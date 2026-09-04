#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static struct {
    int *data;
    int size;
} *instance = NULL;

void initializeSingleton(int size) {
    if (instance == NULL) {
        instance = (struct *)malloc(sizeof(struct));
        instance->data = (int *)malloc(size * sizeof(int));
        instance->size = size;
        srand(time(NULL));
        for (int i = 0; i < size; i++) {
            instance->data[i] = rand() % 100;
        }
    }
}

void printSingletonData() {
    if (instance != NULL) {
        printf("Singleton Data: ");
        for (int i = 0; i < instance->size; i++) {
            printf("%d ", instance->data[i]);
        }
        printf("\n");
    }
}

int main() {
    initializeSingleton(SIZE);
    printSingletonData();
    return 0;
}