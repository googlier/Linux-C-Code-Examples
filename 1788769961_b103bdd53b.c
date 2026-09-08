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

// Factory Method Design Pattern
typedef struct {
    void (*create)()();
} Creator;

void createSingleton() {
    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);
}

Creator* factoryMethod(char* type) {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    if (strcmp(type, "Singleton") == 0) {
        creator->create = createSingleton;
    }
    return creator;
}

int main() {
    srand(time(NULL));

    Creator* creator = factoryMethod("Singleton");
    creator->create();

    free(creator);
    return 0;
}