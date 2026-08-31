```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Singleton
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

void setValue(Singleton* singleton, int value) {
    singleton->value = value;
}

int getValue(Singleton* singleton) {
    return singleton->value;
}

int main() {
    srand(time(NULL));

    int randomValue = rand() % 100;
    Singleton* singleton = getInstance(randomValue);

    setValue(singleton, randomValue + 10);
    int result = getValue(singleton);

    printf("Random Value: %d\n", result);

    return 0;
}
```