#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

void setData(Singleton* s, int data) {
    s->data = data;
}

int getData(Singleton* s) {
    return s->data;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Initial Data: %d\n", getData(singleton));

    int newData = rand() % 100;
    setData(singleton, newData);
    printf("Updated Data: %d\n", getData(singleton));

    return 0;
}