#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_SINGLETON(class, method) \
    static class *instance = NULL; \
    class *method(void) { \
        if (instance == NULL) { \
            instance = (class *)malloc(sizeof(class)); \
            instance->init(); \
        } \
        return instance; \
    }

typedef struct {
    int data;
    INSTANCE_SINGLETON(Singleton, getInstance)
    void init(void) {
        data = rand() % 100;
    }
    void printData(void) {
        printf("Data: %d\n", data);
    }
} Singleton;

// Factory Design Pattern
typedef struct {
    void (*createInstance)(void);
} Factory;

typedef struct {
    void createInstance(void) {
        Singleton *s = Singleton_getInstance();
        s->printData();
    }
} ConcreteFactory;

int main(void) {
    srand(time(NULL));

    Factory *factory = (Factory *)malloc(sizeof(Factory));
    factory->createInstance();

    free(factory);

    return 0;
}