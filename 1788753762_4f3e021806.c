#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        instance.value = rand() % 100;
        instance.count = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)();
} Creator;

Creator* createCreator() {
    static Creator creator = {
        .create = getInstance
    };
    return &creator;
}

int main() {
    srand(time(NULL));
    Creator* creator = createCreator();
    Singleton* instance = creator->create();
    printf("Random Value: %d\n", instance->value);
    return 0;
}