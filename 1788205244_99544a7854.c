#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_USERS 5

typedef struct {
    int id;
    char name[20];
} User;

User* users[MAX_USERS];
int user_count = 0;

User* getUser(int id) {
    for (int i = 0; i < user_count; i++) {
        if (users[i]->id == id) {
            return users[i];
        }
    }
    return NULL;
}

void addUser(int id, char* name) {
    if (user_count >= MAX_USERS) {
        printf("User limit reached\n");
        return;
    }
    users[user_count] = (User*)malloc(sizeof(User));
    users[user_count]->id = id;
    strcpy(users[user_count]->name, name);
    user_count++;
}

// Factory design pattern implementation
typedef User* (*UserFactory)(int, char*);

User* createUser(int id, char* name) {
    static UserFactory factory = NULL;
    if (!factory) {
        factory = (UserFactory)dlsym(RTLD_DEFAULT, "createUser");
        if (!factory) {
            printf("Failed to load factory function\n");
            exit(1);
        }
    }
    return factory(id, name);
}

int main() {
    srand(time(NULL));

    addUser(rand() % 100, "Alice");
    addUser(rand() % 100, "Bob");
    addUser(rand() % 100, "Charlie");

    User* user = getUser(rand() % 100);
    if (user) {
        printf("User found: ID=%d, Name=%s\n", user->id, user->name);
    } else {
        printf("User not found\n");
    }

    for (int i = 0; i < user_count; i++) {
        free(users[i]);
    }

    return 0;
}