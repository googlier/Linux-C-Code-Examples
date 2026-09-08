#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder *instance = NULL;
    if (instance == NULL) {
        instance = (DataHolder*)malloc(sizeof(DataHolder));
        instance->data = (int*)malloc(MAX_SIZE * sizeof(int));
        instance->size = 0;
        srand(time(NULL));
        for (int i = 0; i < MAX_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

int getElement(int index) {
    DataHolder *holder = getInstance();
    if (index >= 0 && index < holder->size) {
        return holder->data[index];
    }
    return -1;
}

void freeInstance() {
    DataHolder *holder = getInstance();
    free(holder->data);
    free(holder);
    getInstance()->data = NULL;
    getInstance()->size = 0;
}

int main() {
    int index = rand() % MAX_SIZE;
    int element = getElement(index);
    printf("Element at index %d is %d\n", index, element);
    freeInstance();
    return 0;
}