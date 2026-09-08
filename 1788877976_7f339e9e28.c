#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
struct Singleton {
    int value;
    static struct Singleton* instance;

    Singleton(int v) : value(v) {}

    static struct Singleton* getInstance(int v) {
        if (instance == NULL) {
            instance = (struct Singleton*) malloc(sizeof(struct Singleton));
            *instance = Singleton(v);
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(randomValue);

    printf("Singleton value: %d\n", singleton->value);

    return 0;
}