#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct students
{
    int id;
    char name[50];
    float fees;
    char course[20];
    struct students *next;
} STD;

void add_student(STD **p);
void allocate_course(STD *p);
void display(STD *p);

int main()
{
    STD *LLL = NULL;
    int choice;
    do
    {
        printf("\n--- Menu system ---");
        printf("\n1: Add student");
        printf("\n2: Allocate Course");
        printf("\n3: Display students");
        printf("\n0: To Exit");
        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                add_student(&LLL);
                break;

            case 2:
                allocate_course(LLL);
                break;

            case 3:
                display(LLL);
                break;

            case 0:
                printf("TYFUTS");
                break;

            default:
                printf("WC TA");
        }
    } while (choice != 0);
    return 0;
}

void add_student(STD **p)
{
    int id;
    STD *cur, *temp;

    printf("\nEnter ID: ");
    scanf("%d", &id);

    cur = *p;
    while (cur != NULL)
    {
        if (cur->id == id)
        {
            printf("\nID already exists!\n");
            return;
        }
        cur = cur->next;
    }

    temp = (STD *)malloc(sizeof(STD));
    temp->id = id;

    printf("Enter name: ");
    scanf(" %[^\n]", temp->name);

    printf("Enter Fees: ");
    scanf("%f", &temp->fees);

    strcpy(temp->course, "Not Assigned");
    temp->next = *p;
    *p = temp;

    printf("\nStudent Registered successfully!\n");
}

void allocate_course(STD *p)
{
    int id, choice;
    printf("\nEnter student ID: ");
    scanf("%d", &id);

    while (p != NULL)
    {
        if (p->id == id)
        {
            if (p->fees <= 0)
            {
                printf("\nPay fees first");
                return;
            }

            printf("\n1: DS \n2: AI \n3: ML \n4: web");

            printf("\nSelect course: ");
            scanf("%d", &choice);
            if (choice == 1)
                strcpy(p->course, "DS");
            else if (choice == 2)
                strcpy(p->course, "AI");
            else if (choice == 3)
                strcpy(p->course, "ML");
            else if (choice == 4)
                strcpy(p->course, "web");
            else
            {
                printf("Wrong course!");
                return;
            }
            printf("\nCourse allocated successfully!\n");
            return;
        }
        p = p->next;
    }
    printf("Student not found!\n");
}

void display(STD *p)
{
    printf("\nID\tName\tFees\tStatus\tCourse\n");

    while (p != NULL)
    {
        printf("%d\t%s\t%.2f\t", p->id, p->name, p->fees);

        if (p->fees > 0)
            printf("Paid\t");
        else
            printf("Unpaid\t");

        printf("%s\n", p->course);
        p = p->next;
    }
}
