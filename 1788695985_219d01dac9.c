#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Function to modify the data
void modifyData(int newData) {
    getInstance()->data = newData;
}

// Function to get the data
int getData() {
    return getInstance()->data;
}

int main() {
    srand(time(NULL));

    int randomValue = rand() % 100;
    modifyData(randomValue);

    printf("Random Data: %d\n", getData());

    return 0;
}