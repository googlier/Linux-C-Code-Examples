#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
struct Singleton {
    int data;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int);
    void (*display)(int);
} Factory;

void createSingleton(Factory* factory, int data) {
    struct Singleton* singleton = getInstance();
    singleton->data = data;
}

void displaySingleton(Factory* factory, int data) {
    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    int random_data = rand() % 100;

    Factory factory = {createSingleton, displaySingleton};
    factory.create(&factory, random_data);
    factory.display(&factory, random_data);

    return 0;
}