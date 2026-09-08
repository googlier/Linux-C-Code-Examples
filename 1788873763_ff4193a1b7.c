#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_PATTERN

#ifdef SINGLETON_PATTERN
#define INSTANCE_TYPE struct Singleton
INSTANCE_TYPE *getInstance();

INSTANCE_TYPE {
    int value;
    INSTANCE_TYPE *instance;
};

INSTANCE_TYPE* getInstance() {
    static INSTANCE_TYPE* instance = NULL;
    if (instance == NULL) {
        instance = (INSTANCE_TYPE*)malloc(sizeof(INSTANCE_TYPE));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}
#endif

// Observer Pattern
#define OBSERVER_PATTERN

#ifdef OBSERVER_PATTERN
#define OBSERVER_TYPE struct Observer
OBSERVER_TYPE* createObserver();
void update(OBSERVER_TYPE* observer, int newValue);

OBSERVER_TYPE {
    int oldValue;
    OBSERVER_TYPE* next;
};

OBSERVER_TYPE* createObserver() {
    OBSERVER_TYPE* observer = (OBSERVER_TYPE*)malloc(sizeof(OBSERVER_TYPE));
    observer->oldValue = -1;
    observer->next = NULL;
    return observer;
}

void update(OBSERVER_TYPE* observer, int newValue) {
    if (observer->oldValue != newValue) {
        printf("Observer value changed from %d to %d\n", observer->oldValue, newValue);
        observer->oldValue = newValue;
    }
}
#endif

int main() {
    srand(time(NULL));

    #ifdef SINGLETON_PATTERN
    INSTANCE_TYPE* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    #endif

    #ifdef OBSERVER_PATTERN
    OBSERVER_TYPE* observer1 = createObserver();
    OBSERVER_TYPE* observer2 = createObserver();

    observer1->next = observer2;

    for (int i = 0; i < 5; i++) {
        getInstance()->value = rand() % 100;
        update(observer1, getInstance()->value);
        update(observer2, getInstance()->value);
    }
    #endif

    return 0;
}