#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Singleton

typedef struct {
    int data[SIZE];
    int count;
    int *next;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {{0}, 0, NULL};
    return &instance;
}

void push(int value) {
    Singleton *instance = getInstance();
    if (instance->count < SIZE) {
        instance->data[instance->count++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int pop() {
    Singleton *instance = getInstance();
    if (instance->count > 0) {
        return instance->data[--instance->count];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        push(rand() % 100);
    }
    for (int i = 0; i < 15; i++) {
        printf("%d ", pop());
    }
    return 0;
}