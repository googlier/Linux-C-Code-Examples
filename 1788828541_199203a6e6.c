#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* s1 = getInstance();
    printf("Random number: %d\n", s1->data);
    return 0;
}