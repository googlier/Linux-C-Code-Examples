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
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setSingletonData(int data) {
    getInstance()->data = data;
}

int getSingletonData() {
    return getInstance()->data;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    setSingletonData(randomData);
    printf("Singleton Data: %d\n", getSingletonData());
    return 0;
}