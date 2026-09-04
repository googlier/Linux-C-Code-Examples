#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern Implementation
struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}