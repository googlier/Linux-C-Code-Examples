```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data[MAX];
    int size;
    int (*add)(int, int*);
    int (*remove)(int, int*);
    int (*get)(int, int*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.size = 0;
        instance.add = (int (*)(int, int*))add;
        instance.remove = (int (*)(int, int*))remove;
        instance.get = (int (*)(int, int*))get;
        initialized = 1;
    }

    return &instance;
}

int add(int value, int* arr) {
    if (arr->size < MAX) {
        arr->data[arr->size++] = value;
        return 1;
    }
    return 0;
}

int remove(int index, int* arr) {
    if (index >= 0 && index < arr->size) {
        for (int i = index; i < arr->size - 1; i++) {
            arr->data[i] = arr->data[i + 1];
        }
        arr->size--;
        return 1;
    }
    return 0;
}

int get(int index, int* arr) {
    if (index >= 0 && index < arr->size) {
        return arr->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    int arr[MAX];
    int value, index;

    // Add random numbers to the array
    for (int i = 0; i < 10; i++) {
        value = rand() % 100;
        if (instance->add(value, arr) == 0) {
            printf("Array is full\n");
        }
    }

    // Remove a random element
    index = rand() % instance->size;
    if (instance->remove(index, arr) == 0) {
        printf("Index out of range\n");
    }

    // Get a random element
    index = rand() % instance->size;
    value = instance->get(index, arr);
    printf("Element at index %d: %d\n", index, value);

    return 0;
}
```