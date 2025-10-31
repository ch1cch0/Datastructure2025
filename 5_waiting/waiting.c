#include <stdio.h>
#include <stdlib.h>

typedef struct waiting {
    int num;
    struct waiting* next;
}waiting;

typedef struct chair {
    struct chair* next;
    struct waiting* waiting_h;
}chair;

struct chair* createChair (struct waiting* h) {
    struct chair* new = (struct chair*)malloc(sizeof(struct chair));
    new->waiting_h = h;
    new->next = NULL;
    return new;
}

struct waiting* createWaiting (int num) {
    struct waiting* new = (struct waiting*)malloc(sizeof(struct waiting));
    new->num = num;
    new->next = NULL;
    return new;
}

void split_chair (struct chair** headRef, int k) {
    struct waiting* current = (*headRef)->waiting_h;
    struct waiting* prev = NULL;
    for(int i = 0; i < k; i++) {
        prev = current;
        current = current->next;
    }

    struct chair* new = createChair(current);
    prev->next = NULL;
    (*headRef)->next = new;
}

void add_waiting (struct chair** headRef, int num, int k) {
    struct waiting* new = createWaiting(num);
    if (*headRef == NULL) *headRef = createChair(new);
    else {
        struct waiting* current = (*headRef)->waiting_h;
        struct waiting* prev = NULL;

        while(current != NULL && current->num < num){
            prev = current;
            current = current->next;
        }

        if(current == NULL && (*headRef)->next != NULL) add_waiting (&((*headRef)->next), num, k);
        else {
            if (prev != NULL) prev->next = new;
            else (*headRef)->waiting_h = new;
            new->next = current;
        }

        current = (*headRef)->waiting_h; int i;
        for(i = 0; current != NULL; i++) current = current->next;
        if (i == k * 2) split_chair(headRef, k);
    }
}

void delete_waiting (struct chair** headRef, int num, int k) {

}

void print_list (struct chair* headRef) {
    if(headRef != NULL){
        struct waiting* current = headRef->waiting_h;
        while(current != NULL){
            printf("%d ", current->num);
            current = current->next;
        }
        printf("\n");
        print_list(headRef->next);
    }
}

int main () {
    int n, k, num;
    char command;
    struct chair* head = NULL;

    scanf("%d %d", &n, &k);

    for(int i = 0; i < 2 * n; i++) {
        scanf("%c %d", &command, &num);
        if(command == '+') add_waiting(&head, num, k);
        else delete_waiting(&head, num, k);
    }

    print_list(head);
}