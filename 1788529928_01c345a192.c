#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int id;
} Singleton;

Singleton* getInstance(int id) {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS && instances[id].id == 0) {
        instances[id].id = id;
        instances[id].data = rand() % 100;
        count++;
    }
    return &instances[id];
}

int main() {
    srand(time(0));
    int id1 = rand() % MAX_OBJECTS;
    int id2 = rand() % MAX_OBJECTS;

    Singleton* obj1 = getInstance(id1);
    Singleton* obj2 = getInstance(id2);

    if (id1 == id2) {
        printf("Both objects point to the same instance\n");
    } else {
        printf("Object 1 data: %d\n", obj1->data);
        printf("Object 2 data: %d\n", obj2->data);
    }

    return 0;
}