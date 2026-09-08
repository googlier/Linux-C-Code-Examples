#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.count = 0;
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX_SIZE) {
        instance->data[instance->count++] = value;
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        addData(rand() % 100);
    }

    printf("Random Data:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", getData(i));
    }
    printf("\n");

    return 0;
}