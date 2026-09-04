#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int *data;
    int size;
} DataHolder;

DataHolder* getInstance(int size) {
    static DataHolder instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.data = (int*)malloc(size * sizeof(int));
        if (instance.data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance.size = size;
        initialized = 1;
    }
    return &instance;
}

void setData(DataHolder* holder, int index, int value) {
    if (index >= holder->size) {
        fprintf(stderr, "Index out of bounds\n");
        return;
    }
    holder->data[index] = value;
}

int getData(DataHolder* holder, int index) {
    if (index >= holder->size) {
        fprintf(stderr, "Index out of bounds\n");
        return -1;
    }
    return holder->data[index];
}

int main() {
    int size = 10;
    DataHolder* holder = getInstance(size);

    // Initialize data
    for (int i = 0; i < size; i++) {
        setData(holder, i, i * 10);
    }

    // Print data
    for (int i = 0; i < size; i++) {
        printf("Data at index %d: %d\n", i, getData(holder, i));
    }

    return 0;
}