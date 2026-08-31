```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass(class_name) \
typedef struct class_name##__Singleton { \
    class_name instance; \
} class_name##__Singleton; \
 \
class_name* class_name##_GetInstance() { \
    static class_name##__Singleton instance = {0}; \
    return &instance.instance; \
}

// Observer Pattern
typedef struct Observer Observer;
typedef struct Observable Observable;

struct Observer {
    void (*update)(Observer*, int);
};

struct Observable {
    Observer* observers[10];
    int observer_count;
};

void Observable_AddObserver(Observable* observable, Observer* observer) {
    observable->observers[observable->observer_count++] = observer;
}

void Observable_Notify(Observable* observable, int data) {
    for (int i = 0; i < observable->observer_count; i++) {
        observable->observers[i]->update(observable->observers[i], data);
    }
}

// Problem: Implement a simple counter that notifies observers when the count reaches a multiple of 5

// Singleton for the Counter
SingletonClass(Counter)

// Counter implementation
typedef struct {
    int count;
    Observable observable;
} Counter;

void Counter_Update(Counter* counter) {
    counter->count++;
    if (counter->count % 5 == 0) {
        Observable_Notify(&counter->observable, counter->count);
    }
}

void Counter_AddObserver(Counter* counter, Observer* observer) {
    Observable_AddObserver(&counter->observable, observer);
}

void Observer_Print(Observer* observer, int data) {
    printf("Count reached %d\n", data);
}

int main() {
    srand(time(NULL));

    Counter* counter = Counter_GetInstance();
    Observer observer = {Observer_Print};

    Counter_AddObserver(counter, &observer);

    for (int i = 0; i < 20; i++) {
        Counter_Update(counter);
    }

    return 0;
}
```