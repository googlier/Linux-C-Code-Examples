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

void setData(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

// Problem: Implement a function to generate a random number between 1 and 100 and store it in the Singleton instance. Then create another function to retrieve the stored number.

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    setData(randomNumber);
    printf("Stored Number: %d\n", getData());
    return 0;
}