#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    struct Singleton* singleton = getInstance(randomData);

    printf("Random data: %d\n", singleton->data);

    return 0;
}