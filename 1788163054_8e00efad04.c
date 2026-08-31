#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instances[MAX_OBJECTS] = { NULL };
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count] = (Singleton*)malloc(sizeof(Singleton));
        instances[count]->data = rand() % 100;
        count++;
    }
    return instances[0];
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
    return 0;
}