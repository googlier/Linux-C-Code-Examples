#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Interface
typedef struct Observer Observer;
typedef void (*UpdateFunc)(Observer*, int);

struct Observer {
    UpdateFunc update;
    Observer* next;
};

// Subject Class
typedef struct Subject Subject;
struct Subject {
    int data;
    Observer* observers;
};

void Subject_AddObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void Subject_RemoveObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void Subject_Notify(Subject* subject, int newData) {
    subject->data = newData;
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, newData);
        observer = observer->next;
    }
}

// Concrete Observer
void ConcreteObserver_Update(Observer* observer, int newData) {
    printf("Observer received data: %d\n", newData);
}

Observer ConcreteObserver_Create() {
    Observer observer;
    observer.update = ConcreteObserver_Update;
    observer.next = NULL;
    return observer;
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observer1 = ConcreteObserver_Create();
    Observer observer2 = ConcreteObserver_Create();

    Subject_AddObserver(&subject, &observer1);
    Subject_AddObserver(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        int newData = rand() % 100;
        Subject_Notify(&subject, newData);
        sleep(1);
    }

    Subject_RemoveObserver(&subject, &observer1);
    Subject_RemoveObserver(&subject, &observer2);

    return 0;
}