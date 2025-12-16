#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// BST node for dictionary
struct WordNode {
 char word[50];
 struct WordNode *left, *right;
};
struct WordNode* insert(struct WordNode *root, const char *word) {
 if (!root) {
 struct WordNode *node = (struct WordNode *)malloc(sizeof(struct
WordNode));
 strcpy(node->word, word); node->left = node->right = NULL; return node;
 }
 int cmp = strcmp(word, root->word);
 if (cmp < 0)
 root->left = insert(root->left, word);
 else if (cmp > 0)
 root->right = insert(root->right, word);
 else
 printf("Duplicate word not allowed.\n");
 return root;
}
struct WordNode* search(struct WordNode *root, const char *word) {
 if (!root || strcmp(word, root->word) == 0) return root;
 if (strcmp(word, root->word) < 0) return search(root->left, word);
 return search(root->right, word);
}
void inorder(struct WordNode *root) {
 if (!root) return;
 inorder(root->left);
 printf("%s\n", root->word);
 inorder(root->right);
}
int countWords(struct WordNode *root) {
 if (!root) return 0;
 return 1 + countWords(root->left) + countWords(root->right);
}
struct WordNode* minValueNode(struct WordNode *node) {
 while (node->left) node = node->left;
 return node;
}
struct WordNode* deleteWord(struct WordNode *root, const char *word) {
 if (!root) return root;
 int cmp = strcmp(word, root->word);
 if (cmp < 0)
 root->left = deleteWord(root->left, word);
 else if (cmp > 0)
 root->right = deleteWord(root->right, word);
 else {
 if (!root->left) {
 struct WordNode *tmp = root->right; free(root); return tmp;
 } else if (!root->right) {1
 struct WordNode *tmp = root->left; free(root); return tmp;
 }
 struct WordNode *tmp = minValueNode(root->right);
 strcpy(root->word, tmp->word);
 root->right = deleteWord(root->right, tmp->word);
 }
 return root;
}
void freeAll(struct WordNode *root) {
 if (!root) return;
 freeAll(root->left); freeAll(root->right); free(root);
}
int main() {
 struct WordNode *root = NULL;
 int ch;
 char word[50];
 while (1) {
 printf("\n1.Insert 2.Search 3.Display 4.Count 5.Delete 6.Exit\nChoice: ");
 scanf("%d", &ch);
 getchar();
 switch(ch) {
 case 1:
 printf("Enter word to insert: ");
 fgets(word, 50, stdin);
 word[strcspn(word, "\n")] = '\0';
 root = insert(root, word);
 break;
 case 2: {
 printf("Enter word to search: ");
 fgets(word, 50, stdin);
 word[strcspn(word, "\n")] = '\0';
 if (search(root, word)) printf("Word found.\n"); else printf("Word not found.\n");
 break;
 }
 case 3:
 printf("Words in dictionary:\n");
 inorder(root);
 break;
 case 4:
 printf("Total words: %d\n", countWords(root)); break;
 case 5: {
 printf("Enter word to delete: ");
 fgets(word, 50, stdin);
 word[strcspn(word, "\n")] = '\0';
 root = deleteWord(root, word);
 break;
 }
 case 6:
 freeAll(root); printf("Exiting.\n"); return 0;
 default: printf("Invalid.\n");
 }
 }
}