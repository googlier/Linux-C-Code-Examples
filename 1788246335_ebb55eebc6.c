#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
struct Singleton {
    int data;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}