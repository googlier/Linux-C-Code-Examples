#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

void createProductA() {
    Singleton* instance = getInstance();
    instance->value = rand() % 100;
}

void createProductB() {
    Singleton* instance = getInstance();
    instance->value += 50;
}

Creator* getCreator(char type) {
    static Creator creatorA = {createProductA};
    static Creator creatorB = {createProductB};
    if (type == 'A') {
        return &creatorA;
    } else {
        return &creatorB;
    }
}

int main() {
    srand(time(NULL));
    Creator* creator = getCreator('A');
    creator->create();
    printf("Value: %d\n", getInstance()->value);

    creator = getCreator('B');
    creator->create();
    printf("Value: %d\n", getInstance()->value);

    return 0;
}