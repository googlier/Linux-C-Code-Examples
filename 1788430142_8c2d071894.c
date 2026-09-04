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
    } else {
        printf("Data overflow\n");
    }
}

void printData() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}