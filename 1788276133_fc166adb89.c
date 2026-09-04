#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton1 = getInstance();
    struct Singleton* singleton2 = getInstance();

    printf("Data in Singleton1: %d\n", singleton1->data);
    printf("Data in Singleton2: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both Singleton1 and Singleton2 are the same instance\n");
    } else {
        printf("Both Singleton1 and Singleton2 are different instances\n");
    }

    return 0;
}