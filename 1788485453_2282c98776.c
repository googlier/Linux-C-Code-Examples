#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[MAX_SIZE];
    int count;
    int* (*add)(struct Singleton*, int);
    int* (*remove)(struct Singleton*, int);
} Singleton;

int* addElement(Singleton* s, int value) {
    if (s->count >= MAX_SIZE) {
        printf("Error: List is full\n");
        return NULL;
    }
    s->data[s->count++] = value;
    return &s->data[s->count - 1];
}

int* removeElement(Singleton* s, int value) {
    for (int i = 0; i < s->count; i++) {
        if (s->data[i] == value) {
            for (int j = i; j < s->count - 1; j++) {
                s->data[j] = s->data[j + 1];
            }
            s->count--;
            return &s->data[i];
        }
    }
    printf("Error: Element not found\n");
    return NULL;
}

Singleton* getSingleton() {
    static Singleton s = {0, addElement, removeElement};
    return &s;
}

int main() {
    srand(time(NULL));
    Singleton* s = getSingleton();
    int value = rand() % 100;

    int* added = s->add(s, value);
    printf("Added: %d\n", *added);

    int* removed = s->remove(s, value);
    if (removed != NULL) {
        printf("Removed: %d\n", *removed);
    }

    return 0;
}