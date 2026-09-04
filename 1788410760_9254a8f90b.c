#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(void);
} Creator;

void creatorA() {
    printf("Object A created\n");
}

void creatorB() {
    printf("Object B created\n");
}

void createObject(Creator* creator) {
    creator->create();
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Using Factory Method Pattern
    Creator* creators[2] = {&creatorA, &creatorB};
    int choice = rand() % 2;
    createObject(creators[choice]);

    return 0;
}