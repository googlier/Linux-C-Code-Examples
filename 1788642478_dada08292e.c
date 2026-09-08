#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        Singleton::instance->data = rand() % 100;
    }
    return Singleton::instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Data: %d\n", singleton->data);
    return 0;
}