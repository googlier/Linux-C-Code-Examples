#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instances[MAX_INSTANCES] = {NULL};
    static int count = 0;
    if (count < MAX_INSTANCES && instances[count] == NULL) {
        instances[count] = (Singleton*)malloc(sizeof(Singleton));
        instances[count]->data = rand() % 100;
        count++;
    }
    return instances[0];
}

// Factory Method Design Pattern
typedef struct {
    void (*generate)(void);
} Factory;

void generateA() {
    printf("Generated A\n");
}

void generateB() {
    printf("Generated B\n");
}

Factory factories[] = {
    {generateA},
    {generateB}
};

Factory* getFactory(int type) {
    if (type >= 0 && type < 2) {
        return &factories[type];
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    int choice = rand() % 2;
    Factory* factory = getFactory(choice);
    if (factory != NULL) {
        factory->generate();
    }

    return 0;
}