#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setRandomData() {
    struct Singleton *s = getInstance();
    s->data = rand() % 100;
}

int getRandomData() {
    struct Singleton *s = getInstance();
    return s->data;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance. Print the random number.

int main() {
    srand(time(NULL));

    setRandomData();
    int randomNumber = getRandomData();

    printf("Random Number: %d\n", randomNumber);

    return 0;
}