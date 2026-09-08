#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance(class_name) \
static class_name* instance = NULL; \
class_name* get_instance() { \
    if (instance == NULL) { \
        instance = (class_name*)malloc(sizeof(class_name)); \
        if (instance == NULL) { \
            return NULL; \
        } \
        instance->init(); \
    } \
    return instance; \
} \
void destroy_instance() { \
    if (instance != NULL) { \
        free(instance); \
        instance = NULL; \
    } \
}

typedef struct {
    int value;
    void init() {
        value = rand() % 100;
    }
    void display() {
        printf("Value: %d\n", value);
    }
} RandomNumberGenerator;

SingletonInstance(RandomNumberGenerator)

int main() {
    srand(time(NULL));
    RandomNumberGenerator* generator = get_instance();
    if (generator != NULL) {
        generator->display();
        destroy_instance();
    } else {
        printf("Failed to create instance\n");
    }
    return 0;
}