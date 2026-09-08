#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

void createProductA() {
    printf("Product A created\n");
}

void createProductB() {
    printf("Product B created\n");
}

Creator* getCreator(char type) {
    static Creator creators[2];
    if (creators[0].create == NULL) {
        creators[0].create = createProductA;
        creators[1].create = createProductB;
    }
    return &creators[type - 'A'];
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);

    char type = rand() % 2 + 'A';
    Creator* creator = getCreator(type);
    creator->create();

    return 0;
}