#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton* instance;
} singleton;

struct Singleton* getInstance() {
    if (singleton.instance == NULL) {
        singleton.instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton.data = rand() % 100;
    }
    return singleton.instance;
}

int getData() {
    return getInstance()->data;
}

void setData(int newData) {
    getInstance()->data = newData;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = getInstance();
    printf("Initial data: %d\n", getData());

    setData(42);
    struct Singleton* s2 = getInstance();
    printf("Data after set: %d\n", getData());

    if (s1 == s2) {
        printf("Singleton pattern works!\n");
    }

    return 0;
}