#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} *singleton_instance = NULL;

struct Singleton* getSingleton() {
    if(singleton_instance == NULL) {
        singleton_instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton_instance->data = rand() % MAX;
        singleton_instance->instance = singleton_instance;
    }
    return singleton_instance;
}

void printData() {
    struct Singleton* instance = getSingleton();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(0));
    printData();
    printData();
    return 0;
}