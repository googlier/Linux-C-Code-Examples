#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern implementation
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = data;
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
    int randomData = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(randomData);

    printf("Initial Data: %d\n", singleton->getData());

    int newData = rand() % 100;
    singleton->setData(newData);

    printf("Updated Data: %d\n", singleton->getData());

    return 0;
}