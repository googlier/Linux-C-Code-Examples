#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand();
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory(int type) {
    if (type == 1) {
        return (Factory*)getSingleton;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory(1);
    Singleton* singleton = factory();
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}