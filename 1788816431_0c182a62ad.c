#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % MAX;
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));
    Singleton *s = getInstance();
    printf("Data: %d\n", s->data);
    return 0;
}