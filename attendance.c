#include <stdio.h>
#include <string.h>
#define FILE_NAME "attendance.dat"

struct Student {
    int roll;
    char name[40];
    int total;      /* classes held */
    int present;    /* classes attended */
};

/* Read an integer; returns -1 for invalid input */
int readInt(const char *prompt)
{
    char line[50];
    int value;
    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin) || sscanf(line, "%d", &value) != 1)
        return -1;
    return value;
}

/* Returns 1 if the roll number is already stored */
int exists(int roll)
{
    struct Student s;
    int found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL)
        return 0;
    while (!found && fread(&s, sizeof s, 1, fp) == 1)
        found = (s.roll == roll);
    fclose(fp);
    return found;
}
//--
void addStudent(void)
{
    struct Student s = {0};
    FILE *fp;
    s.roll = readInt("Roll number: ");
    if (s.roll <= 0 || exists(s.roll)) {
        printf("Invalid or duplicate roll number.\n");
        return;
    }
    printf("Name: ");
    if (!fgets(s.name, sizeof s.name, stdin))
        return;
    s.name[strcspn(s.name, "\n")] = '\0';
    fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("File error.\n");
        return;
    }
    fwrite(&s, sizeof s, 1, fp);
    fclose(fp);
    printf("Student added.\n");
}
//--
/* Mark every student present or absent for one class */
void markAttendance(void)
{
    struct Student s;
    int status;
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    while (fread(&s, sizeof s, 1, fp) == 1) {
        printf("%d %s", s.roll, s.name);
        do {
            status = readInt(" (1 = Present, 0 = Absent): ");
        } while ((status != 0 && status != 1) && !feof(stdin));
        if (feof(stdin))
            break;
        s.total++;
        s.present += status;
        fseek(fp, -(long)sizeof s, SEEK_CUR);
        fwrite(&s, sizeof s, 1, fp);
        fseek(fp, 0L, SEEK_CUR);
    }
    fclose(fp);
}
//--
/* Show percentage and flag students below 75% */
void showReport(void)
{
    struct Student s;
    float percent;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("\nRoll  Name            Present/Total  Percent\n");
    while (fread(&s, sizeof s, 1, fp) == 1) {
        percent = s.total ? 100.0f * s.present / s.total : 0.0f;
        printf("%-5d %-15s %3d/%-9d %6.2f%%%s\n", s.roll, s.name,
               s.present, s.total, percent,
               (s.total && percent < 75.0f) ? "  LOW" : "");
    }
    fclose(fp);
}

int main(void)
{
    int choice;
    do {
        printf("\n=== ATTENDANCE TRACKER ===\n");
        printf("1. Add student\n2. Mark attendance\n");
        printf("3. View report\n4. Exit\n");
        choice = readInt("Enter your choice: ");
        if (feof(stdin))
            break;
        switch (choice) {
        case 1: addStudent(); break;
        case 2: markAttendance(); break;
        case 3: showReport(); break;
        case 4: printf("Thank you.\n"); break;
        default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}
