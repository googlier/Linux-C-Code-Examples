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
        instance->instance = instance;
    }
    return instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Problem: Generate a random number between 1 and 100 and print it
int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    printf("Random number: %d\n", random_number);

    // Using Singleton to ensure only one instance
    Singleton* singleton = getInstance();
    setData(singleton, random_number);
    printf("Data in Singleton instance: %d\n", getData(singleton));

    return 0;
}