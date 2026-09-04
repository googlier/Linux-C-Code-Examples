#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(Type) \
    static Type* instance = NULL; \
    static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; \
    Type* get_instance() { \
        pthread_mutex_lock(&mutex); \
        if (instance == NULL) { \
            instance = (Type*)malloc(sizeof(Type)); \
            if (instance == NULL) { \
                pthread_mutex_unlock(&mutex); \
                return NULL; \
            } \
            Type* temp = instance; \
            pthread_mutex_unlock(&mutex); \
            return temp; \
        } \
        pthread_mutex_unlock(&mutex); \
        return instance; \
    } \
    void destroy_instance() { \
        pthread_mutex_lock(&mutex); \
        if (instance != NULL) { \
            free(instance); \
            instance = NULL; \
        } \
        pthread_mutex_unlock(&mutex); \
    }

typedef struct {
    int number;
} RandomNumberGenerator;

SINGLETON_INSTANCE(RandomNumberGenerator)

void initialize_generator() {
    srand(time(NULL));
    get_instance()->number = rand() % 100;
}

int generate_number() {
    return get_instance()->number;
}

int main() {
    initialize_generator();
    printf("Random Number: %d\n", generate_number());
    destroy_instance();
    return 0;
}