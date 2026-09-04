#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX 100

typedef struct {
    int data[MAX];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.count = 0;
    return &instance;
}

void insert(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX) {
        instance->data[instance->count++] = value;
    }
}

int get(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        insert(rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        printf("%d ", get(i));
    }
    printf("\n");

    return 0;
}