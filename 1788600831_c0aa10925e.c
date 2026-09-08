#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design pattern: Singleton
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % ARRAY_SIZE;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}