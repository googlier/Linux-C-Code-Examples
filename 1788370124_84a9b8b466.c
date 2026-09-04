#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_USERS 100

typedef struct {
    int id;
    char name[50];
} User;

typedef struct {
    User *users[MAX_USERS];
    int count;
} UserContainer;

UserContainer *userContainer = NULL;

User* getUserContainer() {
    if (userContainer == NULL) {
        userContainer = (UserContainer*)malloc(sizeof(UserContainer));
        userContainer->count = 0;
    }
    return userContainer;
}

void addUser(User *user) {
    UserContainer *container = getUserContainer();
    if (container->count < MAX_USERS) {
        container->users[container->count++] = user;
    }
}

User* getUserById(int id) {
    UserContainer *container = getUserContainer();
    for (int i = 0; i < container->count; i++) {
        if (container->users[i]->id == id) {
            return container->users[i];
        }
    }
    return NULL;
}

// Main Program
int main() {
    srand(time(NULL));

    User users[10];
    for (int i = 0; i < 10; i++) {
        users[i].id = i + 1;
        sprintf(users[i].name, "User%d", i + 1);
        addUser(&users[i]);
    }

    int id = rand() % 10 + 1;
    User *user = getUserById(id);
    if (user != NULL) {
        printf("User found: ID = %d, Name = %s\n", user->id, user->name);
    } else {
        printf("User not found\n");
    }

    return 0;
}