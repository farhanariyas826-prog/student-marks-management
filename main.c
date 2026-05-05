#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Step 1: Define the Structure
struct Student {
    int roll_no;
    char name[50];
    float marks[3];
    float total;
};

// Function to add a record
void addStudent() {
    FILE *fp = fopen("students.txt", "ab"); // 'ab' to append in binary mode
    struct Student s;

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll_no);
    printf("Enter Name: ");
    scanf(" %[^\n]s", s.name);
    
    s.total = 0;
    for(int i = 0; i < 3; i++) {
        printf("Enter Marks for Subject %d: ", i + 1);
        scanf("%f", &s.marks[i]);
        s.total += s.marks[i];
    }

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);
    printf("Record added successfully!\n");
}

// Function to display all records
void displayAll() {
    FILE *fp = fopen("students.txt", "rb");
    struct Student s;

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    printf("%-10s %-20s %-10s\n", "Roll No", "Name", "Total");
    
    while(fread(&s, sizeof(struct Student), 1, fp)) {
        printf("%-10d %-20s %-10.2f\n", s.roll_no, s.name, s.total);
    }
    fclose(fp);
}

// Function to generate rank list (Descending order)
void generateRankList() {
    FILE *fp = fopen("students.txt", "rb");
    if (fp == NULL) return;

    struct Student temp, list[100];
    int count = 0;

    // Read file into an array for sorting
    while(fread(&list[count], sizeof(struct Student), 1, fp)) {
        count++;
    }
    fclose(fp);

    // Simple Bubble Sort to arrange by total marks (Descending)
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if(list[j].total < list[j+1].total) {
                temp = list[j];
                list[j] = list[j+1];
                list[j+1] = temp;
            }
        }
    }

    printf("\n--- Rank List (Highest to Lowest) ---\n");
    printf("Rank | Roll No | Name | Total Marks\n");
    for(int i = 0; i < count; i++) {
        printf("%-5d | %-7d | %-15s | %.2f\n", i + 1, list[i].roll_no, list[i].name, list[i].total);
    }
}

int main() {
    int choice;

    while(1) {
        printf("\n1. Add Student\n2. Display All\n3. Rank List\n4. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: generateRankList(); break;
            case 4: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
