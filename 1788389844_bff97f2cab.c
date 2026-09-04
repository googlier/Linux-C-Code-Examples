#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5
typedef struct {
    int id;
    void (*function)();
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int created = 0;
    int id = rand() % MAX_OBJECTS;
    if (!instance) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->id = id;
        created = 1;
    } else if (created && instance->id != id) {
        free(instance);
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->id = id;
    }
    return instance;
}

void display() {
    printf("Singleton ID: %d\n", getInstance()->id);
}

int main() {
    srand(time(0));
    getInstance()->function = display;
    getInstance()->function();
    return 0;
}