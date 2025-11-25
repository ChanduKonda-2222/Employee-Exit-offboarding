#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "employees_exit.dat"
#define MAX_NAME_LEN 100
#define MAX_DEPT_LEN 100
#define MAX_PHONE_LEN 50
#define MAX_REASON_LEN 200
#define MAX_DATE_LEN 20

// ------------------ STRUCT DEFINITION ------------------
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char department[MAX_DEPT_LEN];
    char phone[MAX_PHONE_LEN];
    char exit_reason[MAX_REASON_LEN];
    char exit_date[MAX_DATE_LEN];   // e.g., "12-02-2025"
} Employee;

// ------------------ FUNCTION DECLARATIONS ------------------
void addEmployee();
void viewEmployees();
void searchEmployee();
void updateEmployee();
void deleteEmployee();
int idExists(int id);
void saveEmployee(Employee e);
void loadEmployees(Employee employees[], int *count);
void writeAllEmployees(Employee employees[], int count);

// ------------------ MAIN MENU ------------------
int main() {
    int choice;
    do {
        printf("\n======================================\n");
        printf("     EMPLOYEE EXIT / OFFBOARDING SYSTEM\n");
        printf("======================================\n");
        printf("1. Add Employee Exit Record\n");
        printf("2. View All Exit Records\n");
        printf("3. Search Exit Record\n");
        printf("4. Update Exit Record\n");
        printf("5. Delete Exit Record\n");
        printf("6. Exit\n");
        printf("--------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: viewEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: printf("Goodbye!\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}


// ------------------ ADD EMPLOYEE EXIT RECORD ------------------
void addEmployee() {
    Employee e;

    printf("\n--- Add Employee Exit Record ---\n");
    printf("Enter Employee ID: ");
    scanf("%d", &e.id);
    getchar();

    if (idExists(e.id)) {
        printf("Error: Employee ID already exists!\n");
        return;
    }

    printf("Enter Full Name: ");
    fgets(e.name, sizeof(e.name), stdin);
    e.name[strcspn(e.name, "\n")] = '\0';

    printf("Enter Department: ");
    fgets(e.department, sizeof(e.department), stdin);
    e.department[strcspn(e.department, "\n")] = '\0';

    printf("Enter Phone Number: ");
    fgets(e.phone, sizeof(e.phone), stdin);
    e.phone[strcspn(e.phone, "\n")] = '\0';

    printf("Enter Reason for Exit: ");
    fgets(e.exit_reason, sizeof(e.exit_reason), stdin);
    e.exit_reason[strcspn(e.exit_reason, "\n")] = '\0';

    printf("Enter Exit Date (DD-MM-YYYY): ");
    fgets(e.exit_date, sizeof(e.exit_date), stdin);
    e.exit_date[strcspn(e.exit_date, "\n")] = '\0';

    saveEmployee(e);
    printf("Exit record added successfully!\n");
}


// ------------------ SAVE EMPLOYEE TO FILE ------------------
void saveEmployee(Employee e) {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (!fp) {
        perror("Error opening file");
        return;
    }
    fwrite(&e, sizeof(Employee), 1, fp);
    fclose(fp);
}

// ------------------ CHECK IF ID EXISTS ------------------
int idExists(int id) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) return 0;

    Employee e;
    while (fread(&e, sizeof(Employee), 1, fp)) {
        if (e.id == id) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

// ------------------ VIEW ALL EMPLOYEES ------------------
void viewEmployees() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("No exit records found.\n");
        return;
    }

    Employee e;
    printf("\n%-10s %-20s %-15s %-15s %-25s %-12s\n",
           "ID", "Name", "Department", "Phone", "Exit Reason", "Exit Date");
    printf("---------------------------------------------------------------------------------------------\n");

    while (fread(&e, sizeof(Employee), 1, fp)) {
        printf("%-10d %-20s %-15s %-15s %-25s %-12s\n",
               e.id, e.name, e.department, e.phone, e.exit_reason, e.exit_date);
    }
    fclose(fp);
}

// ------------------ SEARCH EMPLOYEE ------------------
void searchEmployee() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("No records found.\n");
        return;
    }

    int id, found = 0;
    Employee e;

    printf("Enter Employee ID to search: ");
    scanf("%d", &id);

    while (fread(&e, sizeof(Employee), 1, fp)) {
        if (e.id == id) {
            printf("\nEmployee Exit Record Found:\n");
            printf("ID: %d\nName: %s\nDepartment: %s\nPhone: %s\nExit Reason: %s\nExit Date: %s\n",
                   e.id, e.name, e.department, e.phone, e.exit_reason, e.exit_date);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found)
        printf("No employee found with ID %d.\n", id);
}

// ------------------ UPDATE EMPLOYEE EXIT RECORD ------------------
void updateEmployee() {
    Employee employees[200];
    int count = 0, id, found = 0;

    loadEmployees(employees, &count);

    printf("\nEnter Employee ID to update: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < count; i++) {
        if (employees[i].id == id) {
            found = 1;
            printf("Enter new Exit Reason: ");
            fgets(employees[i].exit_reason, sizeof(employees[i].exit_reason), stdin);
            employees[i].exit_reason[strcspn(employees[i].exit_reason, "\n")] = '\0';

            printf("Enter new Exit Date: ");
            fgets(employees[i].exit_date, sizeof(employees[i].exit_date), stdin);
            employees[i].exit_date[strcspn(employees[i].exit_date, "\n")] = '\0';

            printf("Enter new Phone: ");
            fgets(employees[i].phone, sizeof(employees[i].phone), stdin);
            employees[i].phone[strcspn(employees[i].phone, "\n")] = '\0';

            break;
        }
    }

    if (found) {
        writeAllEmployees(employees, count);
        printf("Exit record updated successfully.\n");
    } else {
        printf("Employee ID not found.\n");
    }
}

// ------------------ DELETE EXIT RECORD ------------------
void deleteEmployee() {
    Employee employees[200];
    int count = 0, id, found = 0;

    loadEmployees(employees, &count);

    printf("\nEnter Employee ID to delete: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < count; i++) {
        if (employees[i].id == id) {
            found = 1;

            printf("Are you sure you want to delete %s (ID %d)? (y/n): ",
                   employees[i].name, id);

            char confirm = getchar();
            getchar();

            if (confirm == 'y' || confirm == 'Y') {
                for (int j = i; j < count - 1; j++)
                    employees[j] = employees[j + 1];

                count--;
                writeAllEmployees(employees, count);
                printf("Record deleted successfully.\n");
            } else {
                printf("Deletion cancelled.\n");
            }
            break;
        }
    }

    if (!found)
        printf("Employee ID not found.\n");
}

// ------------------ LOAD & WRITE ALL EMPLOYEES ------------------
void loadEmployees(Employee employees[], int *count) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) return;

    *count = 0;
    while (fread(&employees[*count], sizeof(Employee), 1, fp))
        (*count)++;

    fclose(fp);
}

void writeAllEmployees(Employee employees[], int count) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) {
        perror("Error opening file");
        return;
    }
    fwrite(employees, sizeof(Employee), count, fp);
    fclose(fp);
}
