#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance(int val) {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.value = val;
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % MAX_NUM;

    struct Singleton *singletonInstance = getInstance(randomValue);
    printf("Random value: %d\n", singletonInstance->value);

    return 0;
}