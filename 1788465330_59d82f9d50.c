#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

void displayData(Singleton* s) {
    printf("Data: %d\n", s->data);
}

int main() {
    srand(time(NULL));
    Singleton* s = getInstance();
    displayData(s);
    return 0;
}