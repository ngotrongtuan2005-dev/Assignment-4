#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node* next;
};

// (a) Hien thi danh sach
void display(struct node* head) {
    struct node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// (b) Them vao cuoi danh sach
struct node* addback(struct node* head, int data) {
    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    newNode->data = data;
    newNode->next = NULL;
    if (head == NULL) return newNode;
    struct node* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
    return head;
}

// (c) Tim kiem mot gia tri
struct node* find(struct node* head, int data) {
    struct node* temp = head;
    while (temp != NULL) {
        if (temp->data == data) return temp;
        temp = temp->next;
    }
    return NULL;
}

// (d) Xoa mot node duoc tro boi pelement
struct node* delnode(struct node* head, struct node* pelement) {
    if (head == NULL || pelement == NULL) return head;
    if (head == pelement) {
        struct node* temp = head->next;
        free(head);
        return temp;
    }
    struct node* temp = head;
    while (temp->next != NULL && temp->next != pelement) temp = temp->next;
    if (temp->next == pelement) {
        temp->next = pelement->next;
        free(pelement);
    }
    return head;
}

// (e) Giai phong toan bo danh sach
void freelist(struct node* head) {
    struct node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// (f) Test code
int main() {
    struct node* head = NULL;
    head = addback(head, 10);
    head = addback(head, 20);
    head = addback(head, 30);
    printf("Danh sach ban dau: ");
    display(head);
    
    struct node* found = find(head, 20);
    if(found) head = delnode(head, found);
    
    printf("Sau khi xoa 20: ");
    display(head);
    freelist(head);
    return 0;
}
