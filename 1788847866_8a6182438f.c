#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int data[MAX_VALUE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
    }
    return instance;
}

void addValue(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX_VALUE) {
        instance->data[instance->count++] = value;
    } else {
        printf("Singleton: Maximum capacity reached\n");
    }
}

void printValues() {
    Singleton* instance = getInstance();
    printf("Singleton: Values stored:\n");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    for (int i = 0; i < 15; i++) {
        addValue(rand() % 100);
    }

    printValues();

    return 0;
}