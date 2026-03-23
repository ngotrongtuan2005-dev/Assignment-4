#include <stdio.h>
#include <stdlib.h>

struct tnode {
    int data;
    struct tnode* left;
    struct tnode* right;
};

// (a) Cap phat node moi
struct tnode* talloc(int data) {
    struct tnode* p = (struct tnode*)malloc(sizeof(struct tnode));
    p->data = data;
    p->left = p->right = NULL;
    return p;
}

// (b) Them node vao cay
struct tnode* addnode(struct tnode* root, int data) {
    if (root == NULL) return talloc(data);
    if (data < root->data) root->left = addnode(root->left, data);
    else if (data > root->data) root->right = addnode(root->right, data);
    return root;
}

// (c) Duyet tien thu tu (Pre-order)
void preorder(struct tnode* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// (d) Duyet trung thu tu (In-order) -> Ket qua se duoc sap xep
void inorder(struct tnode* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

// (e) Xoa toan bo cay (Dung Post-order)
int deltree(struct tnode* root) {
    if (root == NULL) return 0;
    int count = deltree(root->left) + deltree(root->right) + 1;
    free(root);
    return count;
}

int main() {
    struct tnode* root = NULL;
    int nodes[] = {3, 1, 0, 2, 8, 6, 5, 9};
    for(int i=0; i<8; i++) root = addnode(root, nodes[i]);
    
    printf("Pre-order: "); preorder(root); printf("\n");
    printf("In-order (Sorted): "); inorder(root); printf("\n");
    
    printf("Da xoa %d nodes.\n", deltree(root));
    return 0;
}
