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
} UserRegistry;

UserRegistry *registry = NULL;

User* getUser(int id) {
    for (int i = 0; i < registry->count; i++) {
        if (registry->users[i]->id == id) {
            return registry->users[i];
        }
    }
    return NULL;
}

void addUser(User *user) {
    if (registry->count < MAX_USERS) {
        registry->users[registry->count++] = user;
    }
}

void initRegistry() {
    registry = (UserRegistry *)malloc(sizeof(UserRegistry));
    registry->count = 0;
}

void destroyRegistry() {
    for (int i = 0; i < registry->count; i++) {
        free(registry->users[i]);
    }
    free(registry);
}

// Programming Problem: Generate a list of random users and add them to a registry using Singleton Design Pattern

int main() {
    srand(time(0));
    initRegistry();

    for (int i = 0; i < 10; i++) {
        User *user = (User *)malloc(sizeof(User));
        user->id = rand() % 1000;
        snprintf(user->name, 50, "User%d", i);
        addUser(user);
    }

    for (int i = 0; i < 5; i++) {
        User *user = getUser(rand() % 1000);
        if (user) {
            printf("Found user: %s\n", user->name);
        } else {
            printf("User not found\n");
        }
    }

    destroyRegistry();
    return 0;
}