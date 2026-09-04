#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE \
    static instance = NULL; \
    if (instance == NULL) { \
        instance = (struct Singleton*) malloc(sizeof(struct Singleton)); \
    } \
    return instance;

struct Singleton {
    int data;
    SINGLETON_INSTANCE;
};

struct Singleton* getInstance() {
    return (struct Singleton*) SINGLETON_INSTANCE;
}

void setData(struct Singleton* instance, int data) {
    instance->data = data;
}

int getData(struct Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    struct Singleton* singletonInstance = getInstance();
    setData(singletonInstance, randomData);

    printf("Random data set in Singleton: %d\n", getData(singletonInstance));

    return 0;
}