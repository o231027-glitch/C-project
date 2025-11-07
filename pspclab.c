#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct employee
{
    int emp_id;
    char name[50];
    char department[50];
    char designation[50];
    float salary;
};

void addRecord();
void displayRecords();
void searchRecord();
void updateRecord();
void deleteRecord();

int main()
{
    int choice;

    while (1)
    {
        printf("\n===== EMPLOYEE RECORD MANAGEMENT SYSTEM =====\n");
        printf("1. Add Employee Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Employee Record\n");
        printf("4. Update Employee Record\n");
        printf("5. Delete Employee Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1: addRecord(); break;
        case 2: displayRecords(); break;
        case 3: searchRecord(); break;
        case 4: updateRecord(); break;
        case 5: deleteRecord(); break;
        case 6: exit(0);
        default: printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

void addRecord()
{
    FILE *fp;
    struct employee e;

    fp = fopen("employees.txt", "a");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Employee ID: ");
    scanf("%d", &e.emp_id);

    printf("Enter Name (no spaces): ");
    scanf("%s", e.name);

    printf("Enter Department (no spaces): ");
    scanf("%s", e.department);

    printf("Enter Designation (no spaces): ");
    scanf("%s", e.designation);

    printf("Enter Salary: ");
    scanf("%f", &e.salary);

    fprintf(fp, "%d|%s|%s|%s|%.2f\n", e.emp_id, e.name, e.department, e.designation, e.salary);
    fclose(fp);

    printf("Record added successfully!\n");
}

void displayRecords()
{
    FILE *fp;
    struct employee e;
    int count = 0;

    fp = fopen("employees.txt", "r");
    if (fp == NULL)
    {
        printf("No records found! Add some records first.\n");
        return;
    }

    printf("\n========================================================================================\n");
    printf("| %-3s | %-6s | %-20s | %-15s | %-15s | %-10s |\n",
           "No", "ID", "Name", "Department", "Designation", "Salary");
    printf("========================================================================================\n");

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%f\n",
                  &e.emp_id, e.name, e.department, e.designation, &e.salary) == 5)
    {
        count++;
        printf("| %-3d | %-6d | %-20s | %-15s | %-15s | %-10.2f |\n",
               count, e.emp_id, e.name, e.department, e.designation, e.salary);
    }

    if (count == 0)
        printf("| %-80s |\n", "No employee records available!");

    printf("========================================================================================\n");

    fclose(fp);
}

void searchRecord()
{
    FILE *fp;
    struct employee e;
    char searchName[50];
    int found = 0;

    fp = fopen("employees.txt", "r");
    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter Employee Name to search: ");
    scanf("%s", searchName);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%f\n",
                  &e.emp_id, e.name, e.department, e.designation, &e.salary) == 5)
    {
        if (strcmp(e.name, searchName) == 0)
        {
            printf("\nRecord Found:\n");
            printf("Employee ID : %d\n", e.emp_id);
            printf("Name        : %s\n", e.name);
            printf("Department  : %s\n", e.department);
            printf("Designation : %s\n", e.designation);
            printf("Salary      : %.2f\n", e.salary);
            found = 1;
        }
    }

    if (!found)
        printf("Employee record not found!\n");

    fclose(fp);
}

void updateRecord()
{
    FILE *fp, *temp;
    struct employee e;
    char searchName[50];
    int found = 0;

    fp = fopen("employees.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter Employee Name to update: ");
    scanf("%s", searchName);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%f\n",
                  &e.emp_id, e.name, e.department, e.designation, &e.salary) == 5)
    {
        if (strcmp(e.name, searchName) == 0)
        {
            printf("Enter new details:\n");
            printf("Enter Employee ID: ");
            scanf("%d", &e.emp_id);
            printf("Enter Name (no spaces): ");
            scanf("%s", e.name);
            printf("Enter Department (no spaces): ");
            scanf("%s", e.department);
            printf("Enter Designation (no spaces): ");
            scanf("%s", e.designation);
            printf("Enter Salary: ");
            scanf("%f", &e.salary);
            found = 1;
        }
        fprintf(temp, "%d|%s|%s|%s|%.2f\n", e.emp_id, e.name, e.department, e.designation, e.salary);
    }

    fclose(fp);
    fclose(temp);
    remove("employees.txt");
    rename("temp.txt", "employees.txt");

    if (found)
        printf("Record updated successfully!\n");
    else
        printf("Employee not found!\n");
}

void deleteRecord()
{
    FILE *fp, *temp;
    struct employee e;
    char searchName[50];
    int found = 0;

    fp = fopen("employees.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter Employee Name to delete: ");
    scanf("%s", searchName);

    while (fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%f\n",
                  &e.emp_id, e.name, e.department, e.designation, &e.salary) == 5)
    {
        if (strcmp(e.name, searchName) != 0)
            fprintf(temp, "%d|%s|%s|%s|%.2f\n", e.emp_id, e.name, e.department, e.designation, e.salary);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);
    remove("employees.txt");
    rename("temp.txt", "employees.txt");

    if (found)
        printf("Employee record deleted successfully!\n");
    else
        printf("Employee not found!\n");
}



    


