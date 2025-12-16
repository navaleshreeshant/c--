#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
// Stack node
struct Node {
 int data;
 struct Node *next;
};
// Push value onto stack
void push(struct Node **top, int value) {
 struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
 newNode->data = value;
 newNode->next = *top;
 *top = newNode;
}
// Pop value from stack
int pop(struct Node **top) {
 if (*top == NULL) {
 printf("Error: Stack underflow\n");
 exit(1);
 }
 struct Node *temp = *top;
 int val = temp->data;
 *top = temp->next;
 free(temp);
 return val;
}
// Check if stack is empty
int isEmpty(struct Node *top) {
 return top == NULL;
}
// Main function
int main() {
 char expr[200];
 struct Node *stack = NULL;
 printf("Enter postfix expression (space separated): ");
 fgets(expr, sizeof(expr), stdin);
 char *token = strtok(expr, " \n");
 while (token != NULL) {
 // If token is a number (handles negative and multi-digit)
 if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1])))
 {
 push(&stack, atoi(token));
 }
 // If token is an operator
 else if (strlen(token) == 1 && strchr("+-*/", token[0]))
 {
 if (isEmpty(stack)) { printf("Error: insufficient operands\n");
exit(1); }
 int b = pop(&stack);
 if (isEmpty(stack)) { printf("Error: insufficient operands\n");
exit(1); }
 int a = pop(&stack);
 int result;
 switch (token[0]) {
 case '+': result = a + b; break;
 case '-': result = a - b; break;
 case '*': result = a * b; break;
 case '/':
 if (b == 0) { printf("Error: division by zero\n"); exit(1);
}
 result = a / b; break;
 }
 push(&stack, result);
 }
 else {
 printf("Error: unknown token '%s'\n", token);
 exit(1);
 }
 token = strtok(NULL, " \n");
 }
 // Final result check
 if (stack && stack->next != NULL) {
 printf("Error: extra operands in expression\n");
 exit(1);
 }
 printf("Result: %d\n", pop(&stack));
 return 0;

}