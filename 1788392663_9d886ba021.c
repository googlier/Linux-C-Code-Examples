#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count].value = rand() % 100;
        return &instances[count++];
    }
    return NULL;
}

int main() {
    srand(time(0));
    Singleton* obj1 = getInstance();
    Singleton* obj2 = getInstance();

    printf("Object 1 value: %d\n", obj1->value);
    printf("Object 2 value: %d\n", obj2->value);

    return 0;
}