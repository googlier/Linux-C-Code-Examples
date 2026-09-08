#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Method Pattern
typedef struct {
    void (*operation)();
} Creator;

void productOperation() {
    Singleton* instance = getInstance();
    printf("Random data from singleton: %d\n", instance->data);
}

Creator* createProduct() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->operation = productOperation;
    return creator;
}

int main() {
    srand(time(NULL));

    Creator* creator = createProduct();
    creator->operation();

    free(creator);

    return 0;
}