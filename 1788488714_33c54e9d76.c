#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton pattern
static int *singleton_data = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int *get_singleton_data() {
    if (singleton_data == NULL) {
        pthread_mutex_lock(&mutex);
        if (singleton_data == NULL) {
            singleton_data = (int *)malloc(sizeof(int));
            *singleton_data = rand() % SIZE;
        }
        pthread_mutex_unlock(&mutex);
    }
    return singleton_data;
}

// Factory pattern
typedef struct {
    int data;
} Product;

typedef struct {
    Product *(*create)();
} Factory;

Factory *get_factory() {
    static Factory *factory = NULL;
    if (factory == NULL) {
        factory = (Factory *)malloc(sizeof(Factory));
        factory->create = (Product *(*)(void))get_singleton_data;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory *factory = get_factory();
    Product *product = factory->create();
    printf("Singleton Data: %d\n", *product);
    return 0;
}