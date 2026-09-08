#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = {NULL};

Singleton* getInstance(int data) {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = data;
    }
    return instance[0];
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

Factory factories[10];

void factory1() {
    printf("Factory 1\n");
}

void factory2() {
    printf("Factory 2\n");
}

void initializeFactories() {
    factories[0] = (Factory){factory1};
    factories[1] = (Factory){factory2};
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton* singleton = getInstance(randomData);
    printf("Singleton Data: %d\n", singleton->data);

    initializeFactories();
    int randomFactory = rand() % 2;
    factories[randomFactory].create();

    return 0;
}