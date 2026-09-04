#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];
    int size;
} ArrayManager;

ArrayManager* getInstance() {
    static ArrayManager* instance = NULL;
    if (instance == NULL) {
        instance = (ArrayManager*)malloc(sizeof(ArrayManager));
        instance->size = 0;
    }
    return instance;
}

void addElement(int num) {
    ArrayManager* manager = getInstance();
    if (manager->size < MAX_SIZE) {
        manager->arr[manager->size++] = num;
    } else {
        printf("Array is full!\n");
    }
}

void displayArray() {
    ArrayManager* manager = getInstance();
    for (int i = 0; i < manager->size; i++) {
        printf("%d ", manager->arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        addElement(rand() % 100);
    }
    displayArray();
    return 0;
}