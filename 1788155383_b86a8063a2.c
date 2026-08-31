#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person* people;
    int size;
    int capacity;
} PersonList;

void initPersonList(PersonList* list) {
    list->people = (Person*)malloc(sizeof(Person) * 10);
    list->size = 0;
    list->capacity = 10;
}

void addPerson(PersonList* list, const char* name, int age) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->people = (Person*)realloc(list->people, sizeof(Person) * list->capacity);
    }
    strcpy(list->people[list->size].name, name);
    list->people[list->size].age = age;
    list->size++;
}

void printPersonList(const PersonList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("Name: %s, Age: %d\n", list->people[i].name, list->people[i].age);
    }
}

void freePersonList(PersonList* list) {
    free(list->people);
}

int main() {
    PersonList list;
    initPersonList(&list);
    addPerson(&list, "Alice", 30);
    addPerson(&list, "Bob", 25);
    printPersonList(&list);
    freePersonList(&list);
    return 0;
}