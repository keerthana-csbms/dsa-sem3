#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
};

void createList(struct Node **head)
{
    struct Node *newNode,*temp;
    int n,i,value;
    printf("Enter number of nodes: ");
    scanf("%d",&n);
    for(i=1;i<=n;i++)
    {
        printf("Enter data for node %d: ",i);
        scanf("%d",&value);
        newNode=(struct Node *)malloc(sizeof(struct Node));
        if(newNode==NULL)
        {
            printf("Memory allocation failed.");
            return;
        }
        newNode->data=value;
        newNode->next=NULL;
        if(*head==NULL)
        {
            newNode->prev=NULL;
            *head=newNode;
        }
        else
        {
            temp=*head;
            while(temp->next!=NULL)
                temp=temp->next;

            temp->next=newNode;
            newNode->prev=temp;
        }
    }
}

void insertLeft(struct Node **head,int key,int value)
{
    struct Node *temp,*newNode;
    temp=*head;
    while(temp!=NULL && temp->data!=key)
        temp=temp->next;
    if(temp==NULL)
    {
        printf("Node not found.");
        return;
    }
    newNode=(struct Node *)malloc(sizeof(struct Node));
    if(newNode==NULL)
    {
        printf("Memory allocation failed.");
        return;
    }

    newNode->data=value;
    newNode->next=temp;
    newNode->prev=temp->prev;
    if(temp->prev!=NULL)
        temp->prev->next=newNode;
    else
        *head=newNode;
    temp->prev=newNode;
    printf("%d inserted to the left of %d.\n",value,key);
}

void deleteNode(struct Node **head,int value)
{
    struct Node *temp=*head;
    while(temp!=NULL && temp->data!=value)
        temp=temp->next;
    if(temp==NULL)
    {
        printf("Element not found.");
        return;
    }

    if(temp->prev!=NULL)
        temp->prev->next=temp->next;
    else
        *head=temp->next;
    if(temp->next!=NULL)
        temp->next->prev=temp->prev;
    printf("%d deleted from the list.\n",value);
    free(temp);
}

void display(struct Node *head)
{
    struct Node *temp=head;
    if(head==NULL)
    {
        printf("List is empty.");
        return;
    }
    printf("Doubly Linked List: NULL <-> ");
    while(temp!=NULL)
    {
        printf("%d <-> ",temp->data);
        temp=temp->next;
    }
    printf("NULL\n");
}

void freeList(struct Node *head)
{
    struct Node *temp;
    while(head!=NULL)
    {
        temp=head;
        head=head->next;
        free(temp);
    }
}

int main()
{
    struct Node *head=NULL;
    int choice,key,value;

    createList(&head);
    printf("\nCreated List:");
    display(head);
    printf("\n1. Insert to the Left of a Node");
    printf("\n2. Delete a Node by Value");
    printf("\n3. Display List");
    printf("\n4. Exit");

    while(1)
    {

        printf("\nEnter your choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("Enter the existing node value: ");
                scanf("%d",&key);

                printf("Enter the new value: ");
                scanf("%d",&value);

                insertLeft(&head,key,value);
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d",&value);

                deleteNode(&head,value);
                break;

            case 3:
                display(head);
                break;

            case 4:

                printf("Exiting program...");
                return 0;

            default:
                printf("Invalid choice!");
        }
    }

    return 0;
}




