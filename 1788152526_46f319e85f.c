#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Pattern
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

    printf("Singleton data: %d\n", singleton1->data);
    printf("Singleton data (again): %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both variables point to the same Singleton instance.\n");
    } else {
        printf("Singleton pattern not enforced.\n");
    }

    free(singleton1);
    free(singleton2);

    return 0;
}