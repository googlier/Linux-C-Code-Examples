#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if(instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Problem: Generate a random number between 1 and 100 and set it as the data in the Singleton
int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    setData(random_number);
    printf("Data in Singleton: %d\n", getData());
    return 0;
}