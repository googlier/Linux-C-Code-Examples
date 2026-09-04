#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int data[SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < SIZE) {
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
    srand(time(0));
    for (int i = 0; i < 5; i++) {
        addData(rand() % 100);
    }
    displayData();
    return 0;
}