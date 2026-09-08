#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[20];
} User;

typedef struct {
    User* users;
    int size;
    int capacity;
} UserList;

User* create_user(int id, const char* name) {
    User* user = (User*)malloc(sizeof(User));
    user->id = id;
    strncpy(user->name, name, 19);
    user->name[19] = '\0';
    return user;
}

void user_list_init(UserList* list) {
    list->users = NULL;
    list->size = 0;
    list->capacity = 0;
}

void user_list_add(UserList* list, User* user) {
    if (list->size >= list->capacity) {
        list->capacity = (list->capacity == 0) ? 1 : list->capacity * 2;
        list->users = (User*)realloc(list->users, list->capacity * sizeof(User));
    }
    list->users[list->size++] = *user;
}

void user_list_free(UserList* list) {
    free(list->users);
}

void print_users(const UserList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("User ID: %d, Name: %s\n", list->users[i].id, list->users[i].name);
    }
}

int main() {
    UserList users;
    user_list_init(&users);

    User* user1 = create_user(1, "Alice");
    User* user2 = create_user(2, "Bob");
    User* user3 = create_user(3, "Charlie");

    user_list_add(&users, user1);
    user_list_add(&users, user2);
    user_list_add(&users, user3);

    print_users(&users);

    user_list_free(&users);

    free(user1);
    free(user2);
    free(user3);

    return 0;
}