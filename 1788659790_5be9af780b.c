#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(Type) \
    static Type* instance = NULL; \
    static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; \
    static Type* getInstance() { \
        if (instance == NULL) { \
            pthread_mutex_lock(&mutex); \
            if (instance == NULL) { \
                instance = (Type*)malloc(sizeof(Type)); \
                if (instance == NULL) { \
                    perror("Memory allocation failed"); \
                    exit(EXIT_FAILURE); \
                } \
                memset(instance, 0, sizeof(Type)); \
                instance->init(); \
            } \
            pthread_mutex_unlock(&mutex); \
        } \
        return instance; \
    } \
    void freeInstance() { \
        pthread_mutex_lock(&mutex); \
        if (instance != NULL) { \
            free(instance); \
            instance = NULL; \
        } \
        pthread_mutex_unlock(&mutex); \
    } \
    void destroy() { \
        freeInstance(); \
    }

typedef struct {
    int value;
    void (*init)();
    void (*increment)();
    void (*decrement)();
} Counter;

void Counter_init() {
    this->value = 0;
}

void Counter_increment() {
    this->value++;
}

void Counter_decrement() {
    this->value--;
}

SINGLETON_INSTANCE(Counter)

int main() {
    srand(time(NULL));
    int operations = rand() % 10 + 1;

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            Counter getInstance();
            Counter_increment(getInstance());
        } else {
            Counter getInstance();
            Counter_decrement(getInstance());
        }
    }

    printf("Final Value: %d\n", Counter_getValue(getInstance()));

    Counter_destroy();

    return 0;
}