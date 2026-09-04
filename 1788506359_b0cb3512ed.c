#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Pattern
typedef struct {
    int* data;
    int count;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.count = 0;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 1000;
        }
    }
    return &instance;
}

int main() {
    DataHolder* holder = getInstance();
    int max = holder->data[0];
    for (int i = 1; i < holder->count; i++) {
        if (holder->data[i] > max) {
            max = holder->data[i];
        }
    }
    printf("Max value: %d\n", max);
    free(holder->data);
    return 0;
}