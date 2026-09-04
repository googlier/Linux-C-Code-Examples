#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Design Pattern: Singleton
// Ensure a class has only one instance and provide a global point of access to it

typedef struct {
    int data[MAX];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void insert(Singleton* instance, int value) {
    if (instance->size < MAX) {
        instance->data[instance->size++] = value;
    }
}

int search(Singleton* instance, int value) {
    for (int i = 0; i < instance->size; i++) {
        if (instance->data[i] == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();

    for (int i = 0; i < 10; i++) {
        int value = rand() % 100;
        insert(instance, value);
    }

    int searchValue = rand() % 100;
    int index = search(instance, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    return 0;
}