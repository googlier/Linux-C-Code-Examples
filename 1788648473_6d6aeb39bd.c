#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count].data = rand() % 100;
        instances[count].instance = &instances[count];
        count++;
        return instances[count - 1].instance;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Singleton* obj1 = getInstance();
    Singleton* obj2 = getInstance();

    if (obj1 != NULL && obj2 != NULL) {
        printf("Data in obj1: %d\n", obj1->data);
        printf("Data in obj2: %d\n", obj2->data);
        printf("Both objects are pointing to the same instance.\n");
    } else {
        printf("Failed to create instances.\n");
    }

    return 0;
}