#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 5

typedef struct {
    int data[MAX];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
        srand(time(NULL));
    }
    return instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX) {
        instance->data[instance->count++] = value;
    }
}

void displayData() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    addData(rand() % 100);
    addData(rand() % 100);
    addData(rand() % 100);
    displayData();
    return 0;
}