#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Pattern Implementation
typedef struct {
    int data[MAX_SIZE];
    int count;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    return &instance;
}

void addElement(int value) {
    Singleton* singleton = getSingleton();
    if (singleton->count < MAX_SIZE) {
        singleton->data[singleton->count++] = value;
    } else {
        printf("Singleton data is full\n");
    }
}

void printElements() {
    Singleton* singleton = getSingleton();
    for (int i = 0; i < singleton->count; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    for (int i = 0; i < 15; i++) {
        addElement(rand() % 100);
    }

    printElements();

    return 0;
}