#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void addObject(int value) {
    Singleton *s = getInstance();
    if (s->count < MAX_OBJECTS) {
        s->data[s->count++] = value;
    }
}

int getObject(int index) {
    Singleton *s = getInstance();
    if (index >= 0 && index < s->count) {
        return s->data[index];
    }
    return -1;
}

// Problem: Implement a program that generates random numbers and stores them in a singleton data structure.
// The program should allow retrieval of these numbers by index.

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        int random_number = rand() % 100;
        addObject(random_number);
        printf("Added number: %d\n", random_number);
    }

    for (int i = 0; i < 5; i++) {
        int retrieved_number = getObject(i);
        if (retrieved_number != -1) {
            printf("Retrieved number at index %d: %d\n", i, retrieved_number);
        } else {
            printf("Index %d out of bounds\n", i);
        }
    }

    return 0;
}