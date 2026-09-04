#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}