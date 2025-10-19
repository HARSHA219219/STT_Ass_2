#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 5
#define MAX_SUBJECTS 5
#define NAME_LEN 30

int main() {
    int choice, i, j;
    int id[MAX_STUDENTS];
    char name[MAX_STUDENTS][NAME_LEN];
    int marks[MAX_STUDENTS][MAX_SUBJECTS];
    int total[MAX_STUDENTS];
    float average[MAX_STUDENTS];
    int studentCount = 0;
    int retry;

    // Initialize arrays
    for (i = 0; i < MAX_STUDENTS; i++) {
        id[i] = 0;
        strcpy(name[i], "");
        for (j = 0; j < MAX_SUBJECTS; j++) {
            marks[i][j] = 0;
        }
        total[i] = 0;
        average[i] = 0.0;
    }

    retry = 1;
    while (retry == 1) {
        printf("\n===== Student Management System =====\n");
        printf("1. Add Student\n");
        printf("2. Enter Marks\n");
        printf("3. Display All Students\n");
        printf("4. Calculate Total and Average\n");
        printf("5. Display Topper\n");
        printf("6. Search Student\n");
        printf("7. Delete Student\n");
        printf("8. Show Grade Report\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (studentCount >= MAX_STUDENTS) {
                printf("Student limit reached!\n");
            } else {
                printf("Enter Student ID: ");
                scanf("%d", &id[studentCount]);
                printf("Enter Student Name: ");
                scanf(" %[^\n]", name[studentCount]);
                studentCount++;
                printf("Student added successfully!\n");
            }
        }

        else if (choice == 2) {
            if (studentCount == 0) {
                printf("No students to enter marks for!\n");
            } else {
                for (i = 0; i < studentCount; i++) {
                    printf("\nEntering marks for %s (ID: %d)\n", name[i], id[i]);
                    for (j = 0; j < MAX_SUBJECTS; j++) {
                        do {
                            printf("Subject %d marks (0-100): ", j + 1);
                            scanf("%d", &marks[i][j]);
                            if (marks[i][j] < 0 || marks[i][j] > 100)
                                printf("Invalid! Enter between 0 and 100.\n");
                        } while (marks[i][j] < 0 || marks[i][j] > 100);
                    }
                }
            }
        }

        else if (choice == 3) {
            if (studentCount == 0) {
                printf("No student data available!\n");
            } else {
                printf("\n----- Student List -----\n");
                for (i = 0; i < studentCount; i++) {
                    printf("\nID: %d\nName: %s\nMarks: ", id[i], name[i]);
                    for (j = 0; j < MAX_SUBJECTS; j++) {
                        printf("%d ", marks[i][j]);
                    }
                    printf("\n");
                }
            }
        }

        else if (choice == 4) {
            if (studentCount == 0) {
                printf("No student data to calculate.\n");
            } else {
                for (i = 0; i < studentCount; i++) {
                    total[i] = 0;
                    for (j = 0; j < MAX_SUBJECTS; j++) {
                        total[i] += marks[i][j];
                    }
                    average[i] = (float)total[i] / MAX_SUBJECTS;
                    printf("\nStudent: %s Total: %d Average: %.2f\n",
                           name[i], total[i], average[i]);
                }
            }
        }

        else if (choice == 5) {
            if (studentCount == 0) {
                printf("No students available!\n");
            } else {
                int topperIndex = 0;
                int maxTotal = total[0];
                for (i = 1; i < studentCount; i++) {
                    if (total[i] > maxTotal) {
                        maxTotal = total[i];
                        topperIndex = i;
                    }
                }
                printf("\nTopper is %s (ID: %d) with Total: %d and Average: %.2f\n",
                       name[topperIndex], id[topperIndex], total[topperIndex], average[topperIndex]);
            }
        }

        else if (choice == 6) {
            if (studentCount == 0) {
                printf("No students to search!\n");
            } else {
                int searchChoice;
                printf("\nSearch by:\n1. ID\n2. Name\nEnter choice: ");
                scanf("%d", &searchChoice);

                int found = 0;
                if (searchChoice == 1) {
                    int sid;
                    printf("Enter ID to search: ");
                    scanf("%d", &sid);
                    for (i = 0; i < studentCount; i++) {
                        if (id[i] == sid) {
                            printf("Student found: %s (ID: %d)\n", name[i], id[i]);
                            found = 1;
                            break;
                        }
                    }
                } else if (searchChoice == 2) {
                    char sname[NAME_LEN];
                    printf("Enter name to search: ");
                    scanf(" %[^\n]", sname);
                    for (i = 0; i < studentCount; i++) {
                        if (strcmp(name[i], sname) == 0) {
                            printf("Student found: %s (ID: %d)\n", name[i], id[i]);
                            found = 1;
                            break;
                        }
                    }
                } else {
                    printf("Invalid search choice!\n");
                }

                if (!found)
                    printf("Student not found!\n");
            }
        }

        else if (choice == 7) {
            if (studentCount == 0) {
                printf("No students to delete!\n");
            } else {
                int delID, found = 0;
                printf("Enter student ID to delete: ");
                scanf("%d", &delID);
                for (i = 0; i < studentCount; i++) {
                    if (id[i] == delID) {
                        found = 1;
                        for (j = i; j < studentCount - 1; j++) {
                            id[j] = id[j + 1];
                            strcpy(name[j], name[j + 1]);
                            for (int k = 0; k < MAX_SUBJECTS; k++) {
                                marks[j][k] = marks[j + 1][k];
                            }
                            total[j] = total[j + 1];
                            average[j] = average[j + 1];
                        }
                        studentCount--;
                        printf("Student deleted successfully.\n");
                        break;
                    }
                }
                if (!found)
                    printf("Student ID not found.\n");
            }
        }

        else if (choice == 8) {
            if (studentCount == 0) {
                printf("No student data available!\n");
            } else {
                printf("\n----- Grade Report -----\n");
                for (i = 0; i < studentCount; i++) {
                    printf("\nID: %d Name: %s Total: %d Average: %.2f\n",
                           id[i], name[i], total[i], average[i]);

                    if (average[i] >= 90)
                        printf("Grade: A+ (Excellent)\n");
                    else if (average[i] >= 80)
                        printf("Grade: A (Very Good)\n");
                    else if (average[i] >= 70)
                        printf("Grade: B (Good)\n");
                    else if (average[i] >= 60)
                        printf("Grade: C (Average)\n");
                    else if (average[i] >= 50)
                        printf("Grade: D (Pass)\n");
                    else
                        printf("Grade: F (Fail)\n");

                    if (average[i] >= 50)
                        printf("Status: PASS\n");
                    else
                        printf("Status: FAIL\n");
                }

                // Optional: Grade distribution
                int pass = 0, fail = 0;
                for (i = 0; i < studentCount; i++) {
                    if (average[i] >= 50)
                        pass++;
                    else
                        fail++;
                }
                printf("\nPass Count: %d, Fail Count: %d\n", pass, fail);
            }
        }

        else if (choice == 9) {
            printf("Exiting program...\n");
            retry = 0;
        }

        else {
            printf("Invalid choice! Try again.\n");
        }

        // Ask to continue
        if (retry == 1) {
            char ans;
            while (1) {
                printf("\nDo you want to continue main menu? (y/n): ");
                scanf(" %c", &ans);
                if (ans == 'y' || ans == 'Y') {
                    break;
                } else if (ans == 'n' || ans == 'N') {
                    retry = 0;
                    break;
                } else {
                    printf("Invalid input! Please enter y or n.\n");
                }
            }
        }
    }

    // Final summary display
    if (studentCount > 0) {
        printf("\n===== Final Summary =====\n");
        for (i = 0; i < studentCount; i++) {
            printf("\nID: %d Name: %s Total: %d Average: %.2f\n",
                   id[i], name[i], total[i], average[i]);
        }
    }

    printf("\nProgram terminated.\n");
    return 0;
}
