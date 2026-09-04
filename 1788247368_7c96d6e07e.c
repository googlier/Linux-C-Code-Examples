#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* get_instance(int value) {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    int i;

    for (i = 0; i < MAX_INSTANCES; i++) {
        if (instance[i] == NULL) {
            instance[i] = (Singleton *)malloc(sizeof(Singleton));
            instance[i]->value = value;
            break;
        }
    }

    if (i == MAX_INSTANCES) {
        printf("Error: Maximum number of instances reached\n");
        return NULL;
    }

    return instance[i];
}

void set_value(Singleton *obj, int value) {
    obj->value = value;
}

int get_value(Singleton *obj) {
    return obj->value;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;
    Singleton *singleton = get_instance(random_value);
    printf("Initial value: %d\n", get_value(singleton));
    set_value(singleton, 123);
    printf("Updated value: %d\n", get_value(singleton));
    return 0;
}