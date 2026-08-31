```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* observer_create(void (*update)(void*));
void observer_destroy(void* observer);
void notify_observers(void* observer, int data);

typedef struct {
    void (*update)(void*);
} Observer;

void* observer_create(void (*update)(void*)) {
    Observer* observer = malloc(sizeof(Observer));
    observer->update = update;
    return observer;
}

void observer_destroy(void* observer) {
    free(observer);
}

void notify_observers(void* observer, int data) {
    Observer* obs = (Observer*)observer;
    obs->update(observer);
}

int main() {
    srand(time(0));

    void observer_update(void* observer) {
        int data = rand() % 100;
        printf("Received data: %d\n", data);
    }

    void* observer = observer_create(observer_update);
    notify_observers(observer, 0);
    observer_destroy(observer);

    return 0;
}
```