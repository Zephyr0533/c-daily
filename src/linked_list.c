#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node head = {0, NULL};

void HeadAdd(int data) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
    if (temp == NULL) {
        printf("malloc failed\n");
        return;
    }

    temp->data = data;
    temp->next = head.next;
    head.next = temp;
}

void TailAdd(int data) {
    struct Node* temp1 = (struct Node*)malloc(sizeof(struct Node));
    if (temp1 == NULL) {
        printf("malloc failed\n");
        return;
    }
    struct Node* temp2;
    temp2 = &head;
    while (temp2->next != NULL) {
        temp2 = temp2->next;
    }
    temp1->data = data;
    temp1->next = NULL;
    temp2->next = temp1;
}

void Delete(int data){
    struct Node* temp1 = &head;
    struct Node* temp2 = head.next;
    while (temp2 != NULL) {
        if (temp2->data == data) {
            temp1->next = temp2->next;
            free(temp2);
            return;
        }
        temp1 = temp2;
        temp2 = temp2->next;
    }
}

void Insert(int data, int position) {
    struct Node* temp1 = (struct Node*)malloc(sizeof(struct Node));
    if (temp1 == NULL) {
        printf("malloc failed\n");
        return;
    }
    temp1->data = data;

    struct Node* temp2 = &head;
    for (int i = 0; i < position && temp2->next != NULL; i++) {
        temp2 = temp2->next;
    }
    temp1->next = temp2->next;
    temp2->next = temp1;
}

void PrintList(void) {
    struct Node* p = head.next;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

void FreeList(void) {
    struct Node* p = head.next;
    while (p != NULL) {
        struct Node* next = p->next;
        free(p);
        p = next;
    }
    head.next = NULL;
}

int main(void) {
    for (int i = 0; i <= 10; i++) {
        HeadAdd(i);
    }
    for (int i = 0; i <= 10; i++) {
        TailAdd(i);
    }
    PrintList();
    Delete(5);
    PrintList();
    Insert(99, 3);
    PrintList();
    FreeList();
    return 0;
}
