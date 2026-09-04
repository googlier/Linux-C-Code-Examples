#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* instance = NULL;
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        if (instance == NULL) {
            exit(1);
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Observer Pattern
typedef struct Observer Observer;
typedef void (*UpdateCallback)(int);

struct Observer {
    UpdateCallback callback;
    Observer* next;
};

Observer* head = NULL;

void addObserver(Observer* observer) {
    observer->next = head;
    head = observer;
}

void removeObserver(Observer* observer) {
    Observer* current = head;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notifyObservers() {
    Observer* current = head;
    while (current != NULL) {
        current->callback(instance[0]);
        current = current->next;
    }
}

int main() {
    Observer observer1 = { .callback = (UpdateCallback)printf };
    Observer observer2 = { .callback = (UpdateCallback)printf };

    addObserver(&observer1);
    addObserver(&observer2);

    int* array = getInstance();
    notifyObservers();

    freeInstance();

    removeObserver(&observer1);
    removeObserver(&observer2);

    return 0;
}