#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
    void (*set_data)(int);
} Singleton;

Singleton* get_singleton_instance();
void set_singleton_data(int value);
int get_singleton_data();

Singleton* instance = NULL;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

Singleton* get_singleton_instance() {
    if (instance == NULL) {
        pthread_mutex_lock(&mutex);
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = 0;
            instance->get_data = get_singleton_data;
            instance->set_data = set_singleton_data;
        }
        pthread_mutex_unlock(&mutex);
    }
    return instance;
}

void set_singleton_data(int value) {
    instance->data = value;
}

int get_singleton_data() {
    return instance->data;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    Singleton* singleton = get_singleton_instance();
    singleton->set_data(random_value);

    printf("Singleton data: %d\n", singleton->get_data());

    return 0;
}