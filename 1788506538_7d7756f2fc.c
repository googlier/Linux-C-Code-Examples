#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

// Problem: Generate a random number and store it in the Singleton instance

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    setData(random_number);

    printf("Random number stored in Singleton instance: %d\n", getData());

    return 0;
}