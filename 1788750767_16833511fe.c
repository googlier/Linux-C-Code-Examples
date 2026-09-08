#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person* people;
    int count;
    int capacity;
} PersonPool;

void initPool(PersonPool* pool, int initialCapacity) {
    pool->people = (Person*)malloc(initialCapacity * sizeof(Person));
    pool->count = 0;
    pool->capacity = initialCapacity;
}

void addPerson(PersonPool* pool, const char* name, int age) {
    if (pool->count >= pool->capacity) {
        pool->capacity *= 2;
        pool->people = (Person*)realloc(pool->people, pool->capacity * sizeof(Person));
    }
    strcpy(pool->people[pool->count].name, name);
    pool->people[pool->count].age = age;
    pool->count++;
}

void freePool(PersonPool* pool) {
    free(pool->people);
    pool->people = NULL;
    pool->count = 0;
    pool->capacity = 0;
}

int main() {
    srand(time(NULL));

    PersonPool pool;
    initPool(&pool, 5);

    const char* names[] = {"Alice", "Bob", "Charlie", "David", "Eve"};
    int numNames = sizeof(names) / sizeof(names[0]);

    for (int i = 0; i < 10; i++) {
        int nameIndex = rand() % numNames;
        int age = rand() % 100;
        addPerson(&pool, names[nameIndex], age);
    }

    for (int i = 0; i < pool.count; i++) {
        printf("Person %d: %s, %d years old\n", i + 1, pool.people[i].name, pool.people[i].age);
    }

    freePool(&pool);

    return 0;
}