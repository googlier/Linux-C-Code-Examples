#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_SINGLETON \
    static struct Singleton *instance = NULL; \
    do { \
        if (instance == NULL) { \
            instance = (struct Singleton *)malloc(sizeof(struct Singleton)); \
            if (instance != NULL) { \
                // Initialize the singleton instance \
            } \
        } \
    } while (0)

struct Singleton {
    int data;
    INSTANCE_SINGLETON;
};

struct Singleton *get_instance() {
    INSTANCE_SINGLETON;
    return instance;
}

int get_data() {
    struct Singleton *singleton = get_instance();
    return singleton->data;
}

void set_data(int value) {
    struct Singleton *singleton = get_instance();
    singleton->data = value;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;
    set_data(random_value);
    printf("Random value set in singleton: %d\n", get_data());
    return 0;
}