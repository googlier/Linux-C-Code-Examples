#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton* next;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance(int data) {
    if(instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->next = NULL;
    }
    return instance;
}

void printData(Singleton* s) {
    printf("Data: %d\n", s->data);
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    
    Singleton* s = getInstance(randomData);
    printData(s);
    
    return 0;
}