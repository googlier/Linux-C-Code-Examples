#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = newData;
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton* singleton = getInstance(randomData);
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}