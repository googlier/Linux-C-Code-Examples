#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
    struct Singleton *GetInstance();
};

struct Singleton *Singleton::GetInstance() {
    if (instance == NULL) {
        instance = (struct Singleton *)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton *singleton = Singleton::GetInstance();
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}