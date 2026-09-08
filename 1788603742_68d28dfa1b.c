#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
} DataHolder;

DataHolder *instance = NULL;

DataHolder* getInstance() {
    if (instance == NULL) {
        if (MAX_INSTANCES == 0) {
            return NULL;
        }
        instance = (DataHolder*)malloc(sizeof(DataHolder));
        instance->data = (int*)malloc(10 * sizeof(int));
        instance->size = 0;
    }
    return instance;
}

void addData(int value) {
    if (instance->size < 10) {
        instance->data[instance->size++] = value;
    }
}

void printData() {
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}