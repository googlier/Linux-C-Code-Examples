#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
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
    printf("Singleton instance value: %d\n", s1->value);
    if (s1 == s2) {
        printf("s1 and s2 point to the same instance\n");
    } else {
        printf("Error: s1 and s2 point to different instances\n");
    }
    return 0;
}