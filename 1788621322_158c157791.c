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
        instance->data = rand() % 100;
    }
    return instance;
}

void setData(Singleton* s, int data) {
    s->data = data;
}

int getData(Singleton* s) {
    return s->data;
}

// Problem: Implement a function to generate a random number and set it in the Singleton instance
int main() {
    srand(time(0));
    Singleton* s = getInstance();
    int randomNum = rand() % 1000;
    setData(s, randomNum);
    printf("Random Number: %d\n", getData(s));
    return 0;
}