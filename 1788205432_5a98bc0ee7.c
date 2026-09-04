#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void printData() {
    struct Singleton* s = getInstance();
    printf("Data: %d\n", s->data);
}

int main() {
    srand(time(NULL));
    printData();
    printData();
    return 0;
}