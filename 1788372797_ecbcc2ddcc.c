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
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();

    if (s1 == s2) {
        printf("Singleton instance is correctly shared\n");
    } else {
        printf("Singleton instance is not shared correctly\n");
    }

    printf("Value: %d\n", s1->value);

    free(s1); // Normally, we would not free the singleton instance
    return 0;
}