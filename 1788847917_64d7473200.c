#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void printData() {
    struct Singleton* singleton = getInstance();
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    printData();
    printData();
    return 0;
}