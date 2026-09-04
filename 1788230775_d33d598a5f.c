#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;
struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton *s1 = getInstance();
    struct Singleton *s2 = getInstance();

    printf("Singleton instance value: %d\n", s1->value);
    printf("s1 and s2 are pointing to the same instance: %s\n", (s1 == s2) ? "Yes" : "No");

    return 0;
}