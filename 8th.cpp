#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Ticket {
 int ticketID;
 char userName[50];
 char issueDescription[100];
 struct Ticket *next;
};
// Enqueue
void enqueue(struct Ticket **front, struct Ticket **rear, int *counter) {
 struct Ticket *newNode = (struct Ticket *)malloc(sizeof(struct Ticket));
 newNode->ticketID = ++(*counter);
 printf("Enter user name: ");
 fgets(newNode->userName, 50, stdin);
 newNode->userName[strcspn(newNode->userName, "\n")] = '\0';
 printf("Enter issue description: ");
 fgets(newNode->issueDescription, 100, stdin);
 newNode->issueDescription[strcspn(newNode->issueDescription, "\n")] = '\0';
 newNode->next = NULL;
 if (*rear == NULL) {
 *front = *rear = newNode;
 } else {
 (*rear)->next = newNode;
 *rear = newNode;
 }
 printf("Ticket %d submitted.\n", newNode->ticketID);
}
// Dequeue
void dequeue(struct Ticket **front, struct Ticket **rear) {
 if (*front == NULL) {
 printf("No tickets to serve.\n");
 return;
 }
 struct Ticket *temp = *front;
 printf("Serving Ticket ID: %d, User: %s, Issue: %s\n", temp->ticketID, temp->userName, temp->issueDescription);*front = temp->next;
 if (*front == NULL) *rear = NULL;
 free(temp);
}
// Display
void display(struct Ticket *front) {
 if (front == NULL) {
 printf("No pending tickets.\n");
 return;
 }
 printf("Pending Tickets:\n");
 struct Ticket *temp = front;
 while (temp) {
 printf("ID: %d | User: %s | Issue: %s\n", temp->ticketID, temp->userName,
temp->issueDescription);
 temp = temp->next;
 }
}
// Free all
void freeAll(struct Ticket *front) {
 while (front) {
 struct Ticket *next = front->next;
 free(front);
 front = next;
 }
}
int main() {
 struct Ticket *front = NULL, *rear = NULL;
 int ticketCounter = 0, choice;
 char newline[2];
 while (1) {
 printf("\nMenu:\n1. Submit Ticket\n2. Serve Ticket\n3. Display All\n4.Exit\nChoice: ");
 scanf("%d", &choice);
 fgets(newline, 2, stdin); // clear newline
 switch (choice) {
 case 1: enqueue(&front, &rear, &ticketCounter); break;
 case 2: dequeue(&front, &rear); break;
 case 3: display(front); break;
 case 4: freeAll(front); printf("Exiting.\n"); return 0;
 default: printf("Invalid.\n");
 }
}
}