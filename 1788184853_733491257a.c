#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
} Person;

typedef struct {
    Person *person;
    int size;
    int capacity;
} PersonList;

void initPersonList(PersonList *list) {
    list->person = NULL;
    list->size = 0;
    list->capacity = 0;
}

void addPerson(PersonList *list, Person person) {
    if (list->size >= list->capacity) {
        list->capacity = (list->capacity == 0) ? 1 : list->capacity * 2;
        list->person = realloc(list->person, list->capacity * sizeof(Person));
    }
    list->person[list->size++] = person;
}

void freePersonList(PersonList *list) {
    for (int i = 0; i < list->size; i++) {
        free(list->person[i].name);
    }
    free(list->person);
    list->person = NULL;
    list->size = 0;
    list->capacity = 0;
}

int main() {
    PersonList people;
    initPersonList(&people);

    Person alice = {"Alice", 30};
    Person bob = {"Bob", 25};
    Person charlie = {"Charlie", 35};

    addPerson(&people, alice);
    addPerson(&people, bob);
    addPerson(&people, charlie);

    for (int i = 0; i < people.size; i++) {
        printf("%s is %d years old\n", people.person[i].name, people.person[i].age);
    }

    freePersonList(&people);

    return 0;
}