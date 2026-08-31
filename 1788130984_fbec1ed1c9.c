```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = (int*)malloc(100 * sizeof(int));
        instance[0]->size = 0;
    }
    return instance[0];
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers[10];
    int observerCount;
    int data;
    void (*attach)(struct Subject *, Observer *);
    void (*detach)(struct Subject *, Observer *);
    void (*notify)(struct Subject *);
} Subject;

void attach(Subject *s, Observer *o) {
    if (s->observerCount < 10) {
        s->observers[s->observerCount++] = o;
    }
}

void detach(Subject *s, Observer *o) {
    for (int i = 0; i < s->observerCount; i++) {
        if (s->observers[i] == o) {
            for (int j = i; j < s->observerCount - 1; j++) {
                s->observers[j] = s->observers[j + 1];
            }
            s->observerCount--;
            break;
        }
    }
}

void notify(Subject *s) {
    for (int i = 0; i < s->observerCount; i++) {
        (s->observers[i])->update(s->data);
    }
}

void update(int newData) {
    printf("Received new data: %d\n", newData);
}

int main() {
    srand(time(NULL));
    Subject subject = {0};
    Observer observer = {update};

    attach(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        int randomData = rand() % 100;
        subject.data = randomData;
        notify(&subject);
    }

    detach(&subject, &observer);

    return 0;
}
```