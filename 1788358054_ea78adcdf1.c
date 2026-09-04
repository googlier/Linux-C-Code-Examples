#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_OBJECTS 100
typedef struct {
    int data;
    int used;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS];
    static int index = 0;
    if (index >= MAX_OBJECTS) {
        return NULL; // No more instances can be created
    }
    if (!instances[index].used) {
        instances[index].used = 1;
        instances[index].data = rand() % 100;
        return &instances[index];
    }
    index++;
    return getInstance();
}

void freeInstance(Singleton* instance) {
    int index = 0;
    while (&instances[index] != instance && index < MAX_OBJECTS) index++;
    if (index < MAX_OBJECTS) instances[index].used = 0;
}

int main() {
    srand(time(NULL));

    Singleton* obj1 = getInstance();
    Singleton* obj2 = getInstance();
    Singleton* obj3 = getInstance();

    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);
    printf("Object 3 data: %d\n", obj3->data);

    freeInstance(obj2);
    Singleton* obj4 = getInstance();

    printf("Object 4 data: %d\n", obj4->data);

    return 0;
}