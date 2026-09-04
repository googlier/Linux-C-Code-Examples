#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void addElement(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX_SIZE) {
        instance->data[instance->count] = value;
        instance->count++;
    }
}

int getElement(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int values[10] = {0};
    for (int i = 0; i < 10; i++) {
        values[i] = rand() % 100;
        addElement(values[i]);
    }
    printf("Values added: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", getElement(i));
    }
    printf("\n");
    return 0;
}