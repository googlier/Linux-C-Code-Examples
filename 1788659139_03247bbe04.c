#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int initialized = 0;
    
    if (!initialized) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
        initialized = 1;
    }
    
    return instance;
}

int main() {
    srand(time(0));
    
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();
    
    if (s1 == s2) {
        printf("Singleton works! Data: %d\n", s1->data);
    } else {
        printf("Singleton failed!\n");
    }
    
    return 0;
}