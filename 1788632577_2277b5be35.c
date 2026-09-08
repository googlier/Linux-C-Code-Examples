#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    static int created = 0;

    if (created < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->value = value;
            instance->instance_count = 1;
        } else {
            instance->instance_count++;
        }
        created++;
    }

    return instance;
}

int main() {
    srand(time(0));
    int random_value = rand() % 100;

    Singleton* singleton_instance = getInstance(random_value);

    printf("Singleton instance value: %d\n", singleton_instance->value);
    printf("Number of instances: %d\n", singleton_instance->instance_count);

    return 0;
}