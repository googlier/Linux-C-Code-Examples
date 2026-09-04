#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
struct Singleton {
    int data;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setData(struct Singleton* instance, int data) {
    instance->data = data;
}

int getData(struct Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(0));
    int random_number = rand() % ARRAY_SIZE;

    struct Singleton* singleton = getInstance();
    setData(singleton, random_number);

    printf("Random number: %d\n", getData(singleton));

    return 0;
}