#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = 0;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    int operations = rand() % 10 + 1;
    struct Singleton *s1 = getInstance();
    struct Singleton *s2 = getInstance();

    if (s1 == s2) {
        printf("Singleton pattern works\n");
    } else {
        printf("Singleton pattern failed\n");
    }

    int i;
    for (i = 0; i < operations; i++) {
        s1->value += rand() % 10;
    }

    printf("Singleton value: %d\n", s1->value);

    free(s1);
    return 0;
}