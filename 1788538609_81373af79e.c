#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void Singleton::setData(int data) {
    instance->data = data;
}

int Singleton::getData() {
    return instance->data;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = Singleton::getInstance();
    printf("Initial data: %d\n", singleton->getData());

    singleton->setData(42);
    printf("Updated data: %d\n", singleton->getData());

    return 0;
}