#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char *name;
    int age;
} Person;

typedef struct {
    void (*add)(struct PersonList *, Person *);
    Person **people;
    int count;
    int capacity;
} PersonList;

void initPersonList(PersonList *list) {
    list->people = (Person **)malloc(sizeof(Person *) * 2);
    list->count = 0;
    list->capacity = 2;
}

void addPerson(PersonList *list, Person *person) {
    if (list->count >= list->capacity) {
        list->capacity *= 2;
        list->people = (Person **)realloc(list->people, sizeof(Person *) * list->capacity);
    }
    list->people[list->count++] = person;
}

void printPersonList(PersonList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Age: %d\n", list->people[i]->name, list->people[i]->age);
    }
}

int main() {
    PersonList list;
    initPersonList(&list);

    Person *p1 = (Person *)malloc(sizeof(Person));
    p1->name = strdup("Alice");
    p1->age = 30;
    addPerson(&list, p1);

    Person *p2 = (Person *)malloc(sizeof(Person));
    p2->name = strdup("Bob");
    p2->age = 25;
    addPerson(&list, p2);

    printPersonList(&list);

    for (int i = 0; i < list.count; i++) {
        free(list.people[i]->name);
        free(list.people[i]);
    }
    free(list.people);

    return 0;
}