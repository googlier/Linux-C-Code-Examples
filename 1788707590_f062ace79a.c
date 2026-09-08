#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance[MAX_INSTANCES];
    if (instance[0].instance_count == 0) {
        instance[0].data = value;
        instance[0].instance_count = 1;
        return &instance[0];
    } else {
        return NULL;
    }
}

void setValue(Singleton* s, int value) {
    if (s != NULL) {
        s->data = value;
    }
}

int getValue(Singleton* s) {
    if (s != NULL) {
        return s->data;
    } else {
        return -1; // Error: Instance not found
    }
}

int main() {
    srand(time(0));
    int random_value = rand() % 100;

    Singleton* instance = getInstance(random_value);
    if (instance == NULL) {
        printf("Failed to create instance\n");
        return 1;
    }

    setValue(instance, 42);
    int value = getValue(instance);
    printf("Singleton value: %d\n", value);

    return 0;
}