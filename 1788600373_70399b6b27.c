#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setData(Singleton* s, int value) {
    s->data = value;
}

int getData(Singleton* s) {
    return s->data;
}

int main() {
    srand(time(NULL));

    // Generate random number
    int randomNumber = rand() % 100;

    // Singleton instance
    Singleton* singletonInstance = getInstance();
    setData(singletonInstance, randomNumber);

    printf("Random Number: %d\n", getData(singletonInstance));

    return 0;
}