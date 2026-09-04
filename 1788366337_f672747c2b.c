#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

    if (instance == NULL) {
        pthread_mutex_lock(&mutex);
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = 0;
            instance->instance_count = 0;
        }
        pthread_mutex_unlock(&mutex);
    }
    return instance;
}

void set_data(Singleton* instance, int data) {
    instance->data = data;
}

int get_data(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int random_value = rand() % 100;
    set_data(singleton, random_value);
    printf("Random Value: %d\n", get_data(singleton));
    return 0;
}