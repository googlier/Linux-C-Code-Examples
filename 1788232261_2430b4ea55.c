#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

int main() {
    Singleton* singleton1 = getInstance();
    singleton1->data = 10;

    Singleton* singleton2 = getInstance();
    printf("Data: %d\n", singleton2->data);

    return 0;
}