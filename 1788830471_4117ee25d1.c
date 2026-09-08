#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();
    printf("s1 value: %d\n", s1->value);
    printf("s2 value: %d\n", s2->value);
    printf("s1 and s2 are the same: %s\n", (s1 == s2) ? "yes" : "no");
    return 0;
}