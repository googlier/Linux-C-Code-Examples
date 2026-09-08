#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char name[MAX_STR_LEN];
    int age;
} Person;

typedef struct {
    Person *persons;
    int count;
} PersonList;

Person* create_person(const char* name, int age) {
    Person* p = (Person*)malloc(sizeof(Person));
    strcpy(p->name, name);
    p->age = age;
    return p;
}

void add_person(PersonList* list, Person* person) {
    list->persons = realloc(list->persons, (list->count + 1) * sizeof(Person));
    list->persons[list->count] = *person;
    list->count++;
}

void print_persons(PersonList* list) {
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Age: %d\n", list->persons[i].name, list->persons[i].age);
    }
}

void free_persons(PersonList* list) {
    for (int i = 0; i < list->count; i++) {
        free(&list->persons[i]);
    }
    free(list->persons);
}

int main() {
    srand(time(NULL));
    PersonList list = {0};
    for (int i = 0; i < 5; i++) {
        char name[MAX_STR_LEN];
        snprintf(name, MAX_STR_LEN, "Person%d", i + 1);
        Person* p = create_person(name, rand() % 100);
        add_person(&list, p);
    }
    print_persons(&list);
    free_persons(&list);
    return 0;
}