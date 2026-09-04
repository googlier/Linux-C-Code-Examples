#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance()
typedef struct Singleton {
    static INSTANCE;
    int data;
    struct Singleton* instance;
    Singleton() {
        data = rand() % 100;
        instance = this;
    }
    INSTANCE {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void printData() {
        printf("Data: %d\n", data);
    }
} Singleton;

INSTANCE;

int main() {
    srand(time(NULL));
    Singleton* s = getInstance();
    s->printData();
    return 0;
}