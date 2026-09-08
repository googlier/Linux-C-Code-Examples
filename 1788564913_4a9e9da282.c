#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    struct Singleton* singletonInstance = Singleton::getInstance(randomData);
    printf("Singleton Data: %d\n", singletonInstance->data);
    return 0;
}