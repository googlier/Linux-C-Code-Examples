#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(Singleton *s, int data) {
    s->data = data;
}

int getData(Singleton *s) {
    return s->data;
}

// Problem: Implement a function that generates a random number between 1 and 100 using the Singleton pattern and store it in the Singleton instance.

int main() {
    srand(time(0));
    Singleton *s = getInstance();
    int randomNumber = rand() % 100 + 1;
    setData(s, randomNumber);
    printf("Random Number: %d\n", getData(s));
    return 0;
}