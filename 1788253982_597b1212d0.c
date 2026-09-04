#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
    int index;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int *)malloc(sizeof(int) * MAX_NUM);
        if (!instance.data) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        instance.size = 0;
        instance.index = 0;
        initialized = 1;
    }
    return &instance;
}

void addData(int num) {
    Singleton *instance = getInstance();
    if (instance->size < MAX_NUM) {
        instance->data[instance->index++] = num;
        instance->size++;
    } else {
        fprintf(stderr, "Data array is full\n");
    }
}

int getData(int index) {
    Singleton *instance = getInstance();
    if (index >= 0 && index < instance->index) {
        return instance->data[index];
    } else {
        fprintf(stderr, "Invalid index\n");
        return -1;
    }
}

void freeSingleton() {
    Singleton *instance = getInstance();
    free(instance->data);
}

int main() {
    srand(time(NULL));
    int numToAdd = rand() % 100;

    addData(numToAdd);
    printf("Added number: %d\n", getData(0));

    freeSingleton();

    return 0;
}