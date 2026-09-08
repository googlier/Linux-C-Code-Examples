#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

Object* objects[MAX_OBJECTS] = {NULL};
int object_count = 0;

Object* get_object(int value) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i]->value == value) {
            return objects[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        objects[object_count] = (Object*)malloc(sizeof(Object));
        objects[object_count]->value = value;
        object_count++;
        return objects[object_count - 1];
    }
    return NULL;
}

// Observer Design Pattern
typedef struct {
    int value;
    void (*callback)(int);
} Observer;

Observer* observers[MAX_OBJECTS] = {NULL};
int observer_count = 0;

void add_observer(int value, void (*callback)(int)) {
    for (int i = 0; i < observer_count; i++) {
        if (observers[i]->value == value) {
            return;
        }
    }
    if (observer_count < MAX_OBJECTS) {
        observers[observer_count] = (Observer*)malloc(sizeof(Observer));
        observers[observer_count]->value = value;
        observers[observer_count]->callback = callback;
        observer_count++;
    }
}

void notify_observers(int value) {
    for (int i = 0; i < observer_count; i++) {
        if (observers[i]->value == value) {
            observers[i]->callback(value);
        }
    }
}

void observer_callback(int value) {
    printf("Observer received value: %d\n", value);
}

// Main function
int main() {
    srand(time(NULL));

    int random_value = rand() % 100;

    Object* obj = get_object(random_value);
    if (obj != NULL) {
        printf("Object value: %d\n", obj->value);
        add_observer(random_value, observer_callback);
        notify_observers(random_value);
    } else {
        printf("Failed to get object\n");
    }

    return 0;
}