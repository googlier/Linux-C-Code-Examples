#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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
    }
    return instance;
}

void setSingletonData(int value) {
    getInstance()->data = value;
}

int getSingletonData() {
    return getInstance()->data;
}

int main() {
    srand(time(0));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    struct Singleton* singleton = getInstance();
    setSingletonData(0);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (array[i] % 2 == 0) {
            setSingletonData(getSingletonData() + array[i]);
        }
    }

    printf("Sum of even numbers: %d\n", getSingletonData());

    free(singleton);
    return 0;
}