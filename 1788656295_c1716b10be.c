#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}