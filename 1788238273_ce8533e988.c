#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Design Pattern: Singleton
typedef struct {
    int *data;
    int size;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder *instance = NULL;
    if (instance == NULL) {
        instance = (DataHolder*)malloc(sizeof(DataHolder));
        instance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance->size = ARRAY_SIZE;
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

// Function to find the maximum element in the array
int findMax() {
    DataHolder *holder = getInstance();
    int max = holder->data[0];
    for (int i = 1; i < holder->size; i++) {
        if (holder->data[i] > max) {
            max = holder->data[i];
        }
    }
    return max;
}

int main() {
    printf("The maximum element in the array is: %d\n", findMax());
    return 0;
}