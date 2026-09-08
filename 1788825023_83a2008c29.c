#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, (int (*)(struct Singleton*))&increment};
    return &instance;
}

int increment(Singleton* instance) {
    return ++instance->value;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Initial Value: %d\n", singleton->value);
    for(int i = 0; i < 5; i++) {
        printf("Incremented Value: %d\n", singleton->increment(singleton));
    }
    return 0;
}