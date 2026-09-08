#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count].data = rand() % 100;
        count++;
        return &instances[count - 1];
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* obj1 = getInstance();
    Singleton* obj2 = getInstance();
    Singleton* obj3 = getInstance();
    Singleton* obj4 = getInstance();
    Singleton* obj5 = getInstance();
    Singleton* obj6 = getInstance();

    if (obj6 == NULL) {
        printf("Cannot create more than %d instances\n", MAX_OBJECTS);
    } else {
        printf("Singleton instance created with data: %d\n", obj6->data);
    }

    return 0;
}