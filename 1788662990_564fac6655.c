#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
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

void addPerson(PersonList *list, Person *person) {
    if (list->size == list->capacity) {
        list->capacity = (list->capacity == 0) ? 1 : list->capacity * 2;
        list->person = (Person*)realloc(list->person, list->capacity * sizeof(Person));
    }
    list->person[list->size++] = *person;
}

void printPersonList(PersonList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("Name: %s, Age: %d\n", list->person[i].name, list->person[i].age);
    }
}

int main() {
    PersonList list;
    initPersonList(&list);

    Person person1 = {"Alice", 30};
    Person person2 = {"Bob", 25};
    Person person3 = {"Charlie", 35};

    addPerson(&list, &person1);
    addPerson(&list, &person2);
    addPerson(&list, &person3);

    printPersonList(&list);

    free(list.person);
    return 0;
}