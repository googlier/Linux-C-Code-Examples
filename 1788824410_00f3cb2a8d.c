#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* get_instance() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance == NULL) {
                return NULL;
            }
            instance->data = rand() % 100;
        }
        instance_count++;
    }
    return instance;
}

void destroy_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
    instance_count = 0;
}

int main() {
    srand(time(NULL));
    Singleton* s1 = get_instance();
    Singleton* s2 = get_instance();
    if (s1 == s2) {
        printf("Singleton design pattern is working. Data: %d\n", s1->data);
    } else {
        printf("Singleton design pattern failed.\n");
    }
    destroy_instance();
    return 0;
}