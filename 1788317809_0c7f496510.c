#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

void displayData(Singleton* instance) {
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(0));
    int randomData = rand() % 100 + 1;
    Singleton* mySingleton = getInstance(randomData);
    displayData(mySingleton);
    return 0;
}