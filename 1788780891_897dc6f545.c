#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count].data = rand() % 100;
        count++;
    }
    return instances;
}

int main() {
    srand(time(NULL));
    Singleton* obj1 = getInstance();
    Singleton* obj2 = getInstance();
    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);
    if (obj1 == obj2) {
        printf("Same instance\n");
    } else {
        printf("Different instances\n");
    }
    return 0;
}