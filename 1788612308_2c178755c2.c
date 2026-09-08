#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton *getInstance(int data) {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int index = 0;

    if (index < MAX_INSTANCES) {
        instances[index].data = data;
        instances[index].instance = &instances[index];
        index++;
    }

    return instances[0].instance;
}

void displayData(Singleton *s) {
    printf("Data: %d\n", s->data);
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Singleton *s = getInstance(randomData);
    displayData(s);

    return 0;
}