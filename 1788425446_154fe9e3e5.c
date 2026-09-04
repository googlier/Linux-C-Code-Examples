#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_USERS 100

typedef struct {
    int id;
    char name[50];
} User;

typedef struct {
    User* users[MAX_USERS];
    int count;
} UserRegistry;

UserRegistry* registry = NULL;

User* create_user(int id, char* name) {
    User* user = (User*)malloc(sizeof(User));
    user->id = id;
    strcpy(user->name, name);
    return user;
}

UserRegistry* get_user_registry() {
    if (registry == NULL) {
        registry = (UserRegistry*)malloc(sizeof(UserRegistry));
        registry->count = 0;
    }
    return registry;
}

void add_user(int id, char* name) {
    UserRegistry* reg = get_user_registry();
    if (reg->count < MAX_USERS) {
        reg->users[reg->count++] = create_user(id, name);
    }
}

void print_users() {
    UserRegistry* reg = get_user_registry();
    for (int i = 0; i < reg->count; i++) {
        printf("User ID: %d, Name: %s\n", reg->users[i]->id, reg->users[i]->name);
    }
}

int main() {
    srand(time(NULL));
    add_user(1, "Alice");
    add_user(2, "Bob");
    print_users();
    return 0;
}