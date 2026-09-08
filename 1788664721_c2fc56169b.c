#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void insert(Singleton* instance, int value) {
    if (instance->count < MAX_SIZE) {
        instance->arr[instance->count++] = value;
    } else {
        printf("Array is full\n");
    }
}

int search(Singleton* instance, int value) {
    for (int i = 0; i < instance->count; i++) {
        if (instance->arr[i] == value) {
            return i;
        }
    }
    return -1;
}

void display(Singleton* instance) {
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();

    for (int i = 0; i < 15; i++) {
        insert(instance, rand() % 100);
    }

    display(instance);

    int searchValue = rand() % 100;
    int index = search(instance, searchValue);
    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    return 0;
}