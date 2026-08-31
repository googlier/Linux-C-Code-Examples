#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setRandomData(Singleton* singleton) {
    singleton->data = rand() % 100;
}

void printData(Singleton* singleton) {
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    setRandomData(singleton);
    printData(singleton);

    return 0;
}