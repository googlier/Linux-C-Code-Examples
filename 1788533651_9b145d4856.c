#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void Singleton::setData(int value) {
    instance->data = value;
}

int Singleton::getData() {
    return instance->data;
}

int main() {
    srand(time(0));
    struct Singleton* singleton = Singleton::getInstance();
    printf("Initial Data: %d\n", singleton->getData());
    singleton->setData(42);
    printf("Updated Data: %d\n", singleton->getData());
    return 0;
}