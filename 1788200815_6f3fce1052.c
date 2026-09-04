#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(int);
} Creator;

void createInt(int data) {
    printf("Creating int: %d\n", data);
}

Creator* getCreator() {
    static Creator* creator = NULL;
    if (creator == NULL) {
        creator = (Creator*)malloc(sizeof(Creator));
        creator->create = createInt;
    }
    return creator;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Creator* creator = getCreator();
    creator->create(singleton->data);

    return 0;
}