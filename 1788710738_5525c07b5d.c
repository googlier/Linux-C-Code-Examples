#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;
static int value = 0;

int* getInstance() {
    if (instance == 0) {
        instance = 1;
        srand(time(0));
        value = rand() % 100;
    }
    return &value;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)();
} Factory;

int createInstance() {
    return *getInstance();
}

Factory factory = {
    .create = createInstance
};

int main() {
    int *instanceValue = factory.create();
    printf("Random Value: %d\n", *instanceValue);
    return 0;
}