#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left, *right;
} Node;

Node* createNode(int val) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = val;
    newNode->left = newNode->right = NULL;
    return newNode;
}

void preorder(Node* root) {
    if (root == NULL) return;
    printf(" %d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf(" %d ", root->data);
    inorder(root->right);
}

void postorder(Node* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf(" %d ", root->data);
}

Node* insertNode(Node* root, int val) {
    if (root == NULL) return createNode(val);
    if (val < root->data) 
        root->left = insertNode(root->left, val);
    else if (val > root->data)
        root->right = insertNode(root->right, val);
    return root;
}

Node* search(Node* root, int val) {
    if (root == NULL || root->data == val) return root;
    if (val < root->data) 
        return search(root->left, val);
    else
        return search(root->right, val);
}

Node* findMin(Node* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

Node* findMax(Node* root) {
    while (root->right != NULL) root = root->right;
    return root;
}

Node* deleteNode(Node* root, int val) {
    if (root == NULL) return NULL;

    if (val < root->data) {
        root->left = deleteNode(root->left, val);
    } else if (val > root->data) {
        root->right = deleteNode(root->right, val);
    } else {
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

int countNodes(Node* root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int countLeafNodes(Node* root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL) return 1;
    return countLeafNodes(root->left) + countLeafNodes(root->right);
}

int findHeight(Node* root) {
    if (root == NULL) return -1;
    int leftHeight = findHeight(root->left);
    int rightHeight = findHeight(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

int main() {
    Node* root = NULL;
    int n, val, choice;

    do {
        printf("==================================================\n");
        printf("        BINARY SEARCH TREE SYSTEM\n");
        printf("==================================================\n");
        printf("[1] Insert Node\n");
        printf("[2] Search Node\n");
        printf("[3] Delete Node\n");
        printf("[4] Inorder Traversal\n");
        printf("[5] Preorder Traversal\n");
        printf("[6] Postorder Traversal\n");
        printf("[7] Find Minimum Value\n");
        printf("[8] Find Maximum Value\n");
        printf("[9] Count Total Nodes\n");
        printf("[10] Count Leaf Nodes\n");
        printf("[11] Find Tree Height\n");
        printf("[12] Exit\n\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                printf("How many nodes do you want to insert? ");
                scanf("%d", &n);
                printf("Enter %d value(s): ", n);
                for (int i = 0; i < n; i++) {
                    scanf("%d", &val);
                    root = insertNode(root, val);
                }
                printf("Inorder Traversal:\n");
                inorder(root);
                printf("\n\n");
                break;

            case 2:
                printf("Enter number to search: ");
                scanf("%d", &val);
                if (search(root, val) != NULL) {
                    printf("\n%d FOUND in the Binary Search Tree.\n\n", val);
                } else {
                    printf("\n%d NOT FOUND in the Binary Search Tree.\n\n", val);
                }
                break;

            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                if (search(root, val) == NULL) {
                    printf("\n%d NOT FOUND in the Binary Search Tree.\n\n", val);
                } else {
                    root = deleteNode(root, val);
                    printf("\n%d deleted.\nInorder Traversal:\n", val);
                    inorder(root);
                    printf("\n\n");
                }
                break;
            
            case 4:
                if (root == NULL) {
                    printf("\nTree is empty.\n\n");
                } else {
                    printf("\nINORDER:\n");
                    inorder(root);
                    printf("\n\n");
                }
                break;

            case 5:
                if (root == NULL) {
                    printf("\nTree is empty.\n\n");
                } else {
                    printf("\nPREORDER:\n");
                    preorder(root);
                    printf("\n\n");
                }
                break;

            case 6:
                if (root == NULL) {
                    printf("\nTree is empty.\n\n");
                } else {
                    printf("\nPOSTORDER:\n");
                    postorder(root);
                    printf("\n\n");
                }
                break;

            case 7:
                if (root == NULL) {
                    printf("\nTree is empty.\n\n");
                } else {
                    printf("\nMinimum Value: %d\n\n", findMin(root)->data);
                }
                break;

            case 8:
                if (root == NULL) {
                    printf("\nTree is empty.\n\n");
                } else {
                    printf("\nMaximum Value: %d\n\n", findMax(root)->data);
                }
                break;

            case 9:
                printf("\nTotal Nodes: %d\n\n", countNodes(root));
                break;

            case 10:
                printf("\nTotal Leaf Nodes: %d\n\n", countLeafNodes(root));
                break;

            case 11:
                printf("\nTree Height: %d\n\n", findHeight(root));
                break;

            case 12:
                printf("\nExiting program. Goodbye!\n");
                break;

            default:
                printf("\nInvalid choice! Please select between 1 and 12.\n\n");
                break;
        }
    } while (choice != 12);

    return 0;
}