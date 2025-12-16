#include <stdio.h>
#include <stdlib.h>
// BST node
struct Student {
 int rollNumber, score;
 struct Student *left, *right;
};
struct Student* insert(struct Student *root, int roll, int score) {
 if (root == NULL) {
 struct Student *node = (struct Student *)malloc(sizeof(struct Student));
 node->rollNumber = roll; node->score = score; node->left = node->right =
NULL;
 return node;
 }
 if (roll < root->rollNumber)
 root->left = insert(root->left, roll, score);
 else if (roll > root->rollNumber)
 root->right = insert(root->right, roll, score);
 else
 printf("Duplicate roll number not allowed.\n");
 return root;
}
struct Student* search(struct Student *root, int roll) {
 if (root == NULL || root->rollNumber == roll) return root;
 if (roll < root->rollNumber) return search(root->left, roll);
 return search(root->right, roll);
}
void inorder(struct Student *root) {
 if (!root) return;
 inorder(root->left);
 printf("Roll: %d Score: %d\n", root->rollNumber, root->score);
 inorder(root->right);
}
void preorder(struct Student *root) {
 if (!root) return;
 printf("Roll: %d Score: %d\n", root->rollNumber, root->score);
 preorder(root->left); preorder(root->right);
}
void postorder(struct Student *root) {
 if (!root) return;
 postorder(root->left); postorder(root->right);
 printf("Roll: %d Score: %d\n", root->rollNumber, root->score);
}
struct Student* minValueNode(struct Student *node) {
 while (node->left) node = node->left;
 return node;
}
struct Student* deleteNode(struct Student *root, int roll) {
 if (root == NULL) return root;
 if (roll < root->rollNumber)
 root->left = deleteNode(root->left, roll);
 else if (roll > root->rollNumber)
 root->right = deleteNode(root->right, roll);
 else {
 if (!root->left) {
 struct Student *tmp = root->right; free(root); return tmp;
 } else if (!root->right) {
 struct Student *tmp = root->left; free(root); return tmp;
 }

 
 struct Student *tmp = minValueNode(root->right);
 root->rollNumber = tmp->rollNumber;
 root->score = tmp->score;
 root->right = deleteNode(root->right, tmp->rollNumber);
 }
 return root;
}
void freeAll(struct Student *root) {
 if (!root) return;
 freeAll(root->left); freeAll(root->right); free(root);
}
int main() {
 struct Student *root = NULL;
 int ch, roll, score;
 while (1) {
 printf("\n1.Insert 2.Search 3.Inorder 4.Preorder 5.Postorder 6.Delete7.Exit\nChoice: ");
scanf("%d", &ch);
 switch(ch) {
 case 1:
 printf("Enter roll number and score: ");
 scanf("%d %d", &roll, &score);
 root = insert(root, roll, score);
 break;
 case 2: {
 printf("Enter roll number to search: ");
 scanf("%d", &roll);
 struct Student *s = search(root, roll);
 if (s) printf("Found. Score: %d\n", s->score);
 else printf("Not found.\n");
 break;
 }
 case 3: { printf("Inorder:\n"); inorder(root); break; }
 case 4: { printf("Preorder:\n"); preorder(root); break; }
 case 5: { printf("Postorder:\n"); postorder(root); break; }
 case 6:
 printf("Enter roll number to delete: ");
 scanf("%d", &roll);
 root = deleteNode(root, roll);
 break;
 case 7:
 freeAll(root); printf("Exiting.\n"); return 0;
 default: printf("Invalid.\n");
 }
 }
}