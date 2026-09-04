#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* s1 = getSingletonInstance();
    struct Singleton* s2 = getSingletonInstance();
    printf("Singleton value: %d\n", s1->value);
    printf("Both pointers point to the same instance: %s\n", s1 == s2 ? "Yes" : "No");
    return 0;
}