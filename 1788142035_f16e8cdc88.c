```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern Implementation
typedef struct Observer Observer;
typedef void (*UpdateFunction)(Observer*);

struct Observer {
    UpdateFunction update;
    struct Observer* next;
};

void update_observer(Observer* observer, int value) {
    observer->update(observer, value);
}

void print_value(Observer* observer, int value) {
    printf("Value: %d\n", value);
}

Observer* create_observer(UpdateFunction update, Observer* next) {
    Observer* new_observer = (Observer*)malloc(sizeof(Observer));
    new_observer->update = update;
    new_observer->next = next;
    return new_observer;
}

// Subject Class
typedef struct Subject Subject;

struct Subject {
    int value;
    Observer* observers;
};

void attach_observer(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void set_value(Subject* subject, int value) {
    subject->value = value;
    Observer* observer = subject->observers;
    while (observer) {
        update_observer(observer, value);
        observer = observer->next;
    }
}

Subject* create_subject() {
    Subject* new_subject = (Subject*)malloc(sizeof(Subject));
    new_subject->value = 0;
    new_subject->observers = NULL;
    return new_subject;
}

int main() {
    srand(time(NULL));
    Subject* subject = create_subject();
    Observer* observer1 = create_observer(print_value, NULL);
    Observer* observer2 = create_observer(print_value, observer1);
    
    attach_observer(subject, observer2);
    
    for (int i = 0; i < 5; i++) {
        int random_value = rand() % 100;
        set_value(subject, random_value);
        sleep(1);
    }
    
    Observer* observer = subject->observers;
    while (observer) {
        Observer* temp = observer;
        observer = observer->next;
        free(temp);
    }
    free(subject);
    
    return 0;
}
```