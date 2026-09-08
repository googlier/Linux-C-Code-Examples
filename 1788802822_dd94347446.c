#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[MAX_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->size = 0;
        srand(time(NULL));
    }
    return instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->size < MAX_SIZE) {
        instance->data[instance->size++] = value;
    }
}

void printData() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    addData(rand() % 100);
    addData(rand() % 100);
    printData();
    return 0;
}