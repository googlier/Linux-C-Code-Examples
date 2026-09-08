#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingletonInstance() {
    if(instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setSingletonData(int data) {
    struct Singleton *s = getSingletonInstance();
    s->data = data;
}

int getSingletonData() {
    struct Singleton *s = getSingletonInstance();
    return s->data;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    setSingletonData(randomData);

    printf("Singleton Data: %d\n", getSingletonData());

    return 0;
}