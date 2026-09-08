#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonMethodName getInstance
#define SingletonInstanceName instance
#define SingletonConstructorName Singleton
#define SingletonDestructorName ~Singleton
#define SingletonLockName lock
#define SingletonUnlockName unlock
#define SingletonMutexType pthread_mutex_t
#define SingletonMutexLock pthread_mutex_lock
#define SingletonMutexUnlock pthread_mutex_unlock

typedef struct Singleton {
    SingletonMutexType mutex;
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        SingletonMutexLock(&instance->mutex);
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            SingletonMutexLock(&instance->mutex);
            instance->value = rand() % 100;
        }
        SingletonMutexUnlock(&instance->mutex);
    }
    return instance;
}

void SingletonSetValue(int value) {
    Singleton* instance = SingletonGetInstance();
    SingletonMutexLock(&instance->mutex);
    instance->value = value;
    SingletonMutexUnlock(&instance->mutex);
}

int SingletonGetValue() {
    Singleton* instance = SingletonGetInstance();
    int value;
    SingletonMutexLock(&instance->mutex);
    value = instance->value;
    SingletonMutexUnlock(&instance->mutex);
    return value;
}

int main() {
    srand(time(NULL));
    printf("Random Value: %d\n", SingletonGetValue());
    SingletonSetValue(42);
    printf("Updated Value: %d\n", SingletonGetValue());
    return 0;
}