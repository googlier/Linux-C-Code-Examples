#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
static int instance = 0;
static int* getInstance() {
    if (instance == 0) {
        instance = 1;
        return &instance;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

void concreteCreator() {
    printf("Concrete Creator\n");
}

Creator creator = {concreteCreator};

int main() {
    int* instance = getInstance();
    printf("Instance: %d\n", *instance);
    creator.create();
    return 0;
}