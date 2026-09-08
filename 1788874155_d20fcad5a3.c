#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*create)();
} Creator;

void createConcreteProductA() {
    printf("Creating Product A\n");
}

void createConcreteProductB() {
    printf("Creating Product B\n");
}

Creator creators[2] = {
    {createConcreteProductA},
    {createConcreteProductB}
};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    int choice = rand() % 2;
    creators[choice].create();

    return 0;
}