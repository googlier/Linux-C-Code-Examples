#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setSingletonData(int value) {
    struct Singleton* instance = getSingletonInstance();
    instance->data = value;
}

int getSingletonData() {
    struct Singleton* instance = getSingletonInstance();
    return instance->data;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    setSingletonData(randomValue);
    printf("Random value stored in Singleton: %d\n", getSingletonData());
    return 0;
}