#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton1 = getInstance();
    struct Singleton* singleton2 = getInstance();

    printf("Singleton 1 Data: %d\n", singleton1->data);
    printf("Singleton 2 Data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both pointers point to the same instance\n");
    } else {
        printf("Both pointers point to different instances\n");
    }

    free(singleton1);
    free(singleton2);

    return 0;
}