#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    struct Singleton* singletonInstance = getInstance();
    singletonInstance->data = randomNumber;

    printf("Random Number: %d\n", singletonInstance->data);

    return 0;
}