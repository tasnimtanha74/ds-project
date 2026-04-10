#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int resources[3] = {100,100,100}; // Food, Water, Medicine

void showResources()
{
    printf("\nResources Status:\n");
    printf("Food: %d\n", resources[0]);
    printf("Water: %d\n", resources[1]);
    printf("Medicine: %d\n", resources[2]);
}




struct Area
{
    char name[50];
    struct Area *next;
};

struct Area*head=NULL;

void addArea(char name[])
{
    struct Area*newNode=(struct Area*)malloc(sizeof(struct Area));
    strcpy(newNode->name,name);
    newNode->next=head;
    head=newNode;
    printf("Area Added Successfully!\n");
}

void showAreas()
{
    struct Area *temp = head;
    printf("\nAffected Areas:\n");
    while(temp!=NULL)
     {
        printf("- %s\n", temp->name);
        temp=temp->next;
    }
}
struct Request
{
    char area[50];
    int type; //0 food 1 water 2 medicine
};

struct Request queue[50];
int front=-1,rear=-1;

void enqueue(char area[], int type)
{
    if(rear==49)
        return;

    if(front==-1) front=0;

    rear++;
    strcpy(queue[rear].area,area);
    queue[rear].type=type;

    printf("Normal Request Added!\n");
}

struct Request dequeue()
{
    struct Request r = queue[front];
    front++;
    if(front>rear) front=rear=-1;
    return r;
}





struct Request pQueue[50];
int pSize=0;

void addEmergency(char area[], int type)
{
    strcpy(pQueue[pSize].area,area);
    pQueue[pSize].type=type;
    pSize++;

    printf("Emergency Request Added!\n");
}

struct Request processEmergency()
{
    pSize--;
    return pQueue[pSize];
}







char history[100][100];
int top=-1;

void pushHistory(char action[])
{
    top++;
    strcpy(history[top],action);
}

void showHistory()
{
    printf("\nAction History:\n");
    for(int i=top;i>=0;i--)
        printf("%s\n",history[i]);
}








void distribute(struct Request r)
{
    if(resources[r.type] > 0)
    {
        resources[r.type]--;

        char action[100];
        sprintf(action,"Resource sent to %s",r.area);
        pushHistory(action);

        printf("Resource Distributed to %s\n", r.area);
    }
    else
        printf("Resource Not Available!\n");
}






int main()
{
    int choice,type;
    char area[50];

    while(1)
    {
        printf("\n===== Disaster Management System =====\n");
        printf("1. Add Affected Area\n");
        printf("2. Show Areas\n");
        printf("3. Add Normal Request\n");
        printf("4. Add Emergency Request\n");
        printf("5. Process Request\n");
        printf("6. Show Resources\n");
        printf("7. Show History\n");
        printf("0. Exit\n");

        scanf("%d",&choice);

        switch(choice)
        {
        case 1:
            printf("Enter Area Name: ");
            scanf("%s",area);
            addArea(area);
            break;

        case 2:
            showAreas();
            break;

        case 3:
            printf("Area: ");
            scanf("%s",area);
            printf("Type (0 Food 1 Water 2 Medicine): ");
            scanf("%d",&type);
            enqueue(area,type);
            break;

        case 4:
            printf("Area: ");
            scanf("%s",area);
            printf("Type (0 Food 1 Water 2 Medicine): ");
            scanf("%d",&type);
            addEmergency(area,type);
            break;

        case 5:
            if(pSize>0)
                distribute(processEmergency());
            else if(front!=-1)
                distribute(dequeue());
            else
                printf("No Requests!\n");
            break;

        case 6:
            showResources();
            break;

        case 7:
            showHistory();
            break;

        case 0:
            exit(0);
        }
    }
}
