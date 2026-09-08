#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* get_instance(int data) {
    if (instance_count < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = data;
            instance_count++;
        }
    }
    return instance;
}

void destroy_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(0));
    int random_data = rand() % 100;

    Singleton* singleton1 = get_instance(random_data);
    printf("Singleton Data: %d\n", singleton1->data);

    Singleton* singleton2 = get_instance(random_data + 1);
    printf("Singleton Data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Both instances are different.\n");
    }

    destroy_instance();

    return 0;
}