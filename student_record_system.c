#include <stdio.h>
#include <string.h>

struct Student
{
    int roll;
    char name[50];
    int marks[3];
    int total;
    float average;
};

// Function to add student details
void addStudent(struct Student *s)
{
    int i;

    printf("\nEnter Roll Number: ");
    scanf("%d", &s->roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s->name);

    printf("Enter marks of three subjects:\n");

    s->total = 0;

    for(i = 0; i < 3; i++)
    {
        scanf("%d", &s->marks[i]);
        s->total = s->total + s->marks[i];
    }

    s->average = s->total / 3.0;

    printf("Student record added successfully!\n");
}

// Function to display student details
void displayStudent(struct Student *s)
{
    int i;

    printf("\nRoll Number: %d", s->roll);
    printf("\nName: %s", s->name);

    printf("\nMarks: ");

    for(i = 0; i < 3; i++)
    {
        printf("%d ", s->marks[i]);
    }

    printf("\nTotal Marks: %d", s->total);
    printf("\nAverage Marks: %.2f\n", s->average);
}

// Function to display all students
void displayAll(struct Student s[], int n)
{
    int i;

    if(n == 0)
    {
        printf("\nNo student records available.\n");
        return;
    }

    for(i = 0; i < n; i++)
    {
        displayStudent(&s[i]);
    }
}

// Function to search student
void searchStudent(struct Student s[], int n)
{
    int roll, i, found = 0;

    printf("\nEnter roll number to search: ");
    scanf("%d", &roll);

    for(i = 0; i < n; i++)
    {
        if(s[i].roll == roll)
        {
            displayStudent(&s[i]);
            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nStudent not found.\n");
    }
}

// Function to save records in file
void saveFile(struct Student s[], int n)
{
    FILE *fp;

    fp = fopen("student.dat", "wb");

    if(fp == NULL)
    {
        printf("File cannot be opened.\n");
        return;
    }

    fwrite(s, sizeof(struct Student), n, fp);

    fclose(fp);

    printf("\nRecords saved successfully.\n");
}

// Function to retrieve records from file
void retrieveFile(struct Student s[], int *n)
{
    FILE *fp;

    fp = fopen("student.dat", "rb");

    if(fp == NULL)
    {
        printf("\nFile not found.\n");
        return;
    }

    *n = fread(s, sizeof(struct Student), 5, fp);

    fclose(fp);

    printf("\nRecords retrieved successfully.\n");
}

int main()
{
    struct Student s[5];
    int n = 0;
    int choice;

    do
    {
        printf("\n\n===== STUDENT RECORD SYSTEM =====\n");

        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Calculate Total and Average\n");
        printf("5. Save Records\n");
        printf("6. Retrieve Records\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                if(n < 5)
                {
                    addStudent(&s[n]);
                    n++;
                }
                else
                {
                    printf("\nMaximum 5 students allowed.\n");
                }
                break;

            case 2:
                displayAll(s, n);
                break;

            case 3:
                searchStudent(s, n);
                break;

            case 4:
                displayAll(s, n);
                break;

            case 5:
                saveFile(s, n);
                break;

            case 6:
                retrieveFile(s, &n);
                break;

            case 7:
                printf("\nExiting program...\n");
                break;

            default:
                printf("\nInvalid choice. Try again.\n");
        }

    } while(choice != 7);

    return 0;
}
