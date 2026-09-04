#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton getInstance(int val) {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->value = val;
    }
    return instance;
}

int main() {
    srand(time(0));

    int random_value = rand() % 100;
    struct Singleton* singleton_instance = getInstance(random_value);
    
    printf("Singleton value: %d\n", singleton_instance->value);

    return 0;
}