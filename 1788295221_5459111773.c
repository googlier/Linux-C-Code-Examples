#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)(void);
    void (*set_value)(int);
} Singleton;

Singleton* Singleton_get_instance() {
    static Singleton instance = {0};
    static int initialized = 0;
    if (!initialized) {
        instance.get_value = &instance.value;
        instance.set_value = (void (*)(int))(&instance.value = *instance.get_value);
        initialized = 1;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef void (*UpdateFunction)(int);

struct Observer {
    UpdateFunction update;
    Observer* next;
};

void Subject_notify(int value) {
    Observer* observer = observer_list;
    while (observer) {
        observer->update(value);
        observer = observer->next;
    }
}

void Observer_add(Observer* observer) {
    if (!observer_list) {
        observer_list = observer;
    } else {
        Observer* last = observer_list;
        while (last->next) {
            last = last->next;
        }
        last->next = observer;
    }
}

Observer observer_list = {0};

// Main Code
int main() {
    srand(time(NULL));
    Singleton* singleton = Singleton_get_instance();
    int random_value = rand() % 100;

    singleton->set_value(random_value);
    printf("Singleton value: %d\n", singleton->get_value());

    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = (UpdateFunction)printf;
    observer->next = NULL;

    Observer_add(observer);
    Subject_notify(random_value * 2);

    free(observer);
    return 0;
}