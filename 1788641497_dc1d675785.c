#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;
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

void setData(int data) {
    struct Singleton* instance = getSingletonInstance();
    instance->data = data;
}

int getData() {
    struct Singleton* instance = getSingletonInstance();
    return instance->data;
}

int main() {
    srand(time(NULL));

    int randomData = rand() % 100;
    setData(randomData);

    printf("Data from Singleton: %d\n", getData());

    return 0;
}