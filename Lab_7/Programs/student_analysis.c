#include <stdio.h>

#define MAX_STUDENTS 5
#define MAX_SUBJECTS 5
#define NAME_LEN 20

int main() {
    int n, i, j, k, retry, option;
    int id[MAX_STUDENTS];
    char name[MAX_STUDENTS][NAME_LEN];
    char ch;
    int marks[MAX_STUDENTS][MAX_SUBJECTS];
    int sum[MAX_STUDENTS];
    int average[MAX_STUDENTS];
    int classAverage;
    int aboveAverage;
    int belowAverage = 0;
    int perfectScores = 0;
    int totalMarks = 0;
    int tempVar = 0;

    printf("Enter number of students (max %d): ", MAX_STUDENTS);
    scanf("%d", &n);

    // Input student data
    for (i = 0; i < n; i++) {
        printf("\nEnter details for student %d\n", i + 1);
        printf("ID: ");
        scanf("%d", &id[i]);

        printf("Name (single word only): ");
        scanf("%s", name[i]);

        sum[i] = 0;
        for (j = 0; j < MAX_SUBJECTS; j++) {
            printf("Marks in subject %d: ", j + 1);
            scanf("%d", &marks[i][j]);
            sum[i] += marks[i][j];

            if (marks[i][j] == 100)
                perfectScores++;

            if (marks[i][j] < 40)
                belowAverage++;
            else if (marks[i][j] >= 40 && marks[i][j] < 60)
                tempVar++;
            else if (marks[i][j] >= 60 && marks[i][j] < 80)
                tempVar += 2;
            else
                tempVar += 3;
        }
        average[i] = sum[i] / MAX_SUBJECTS;
        totalMarks += sum[i];
    }

    // Print student details with grade
    printf("\nStudent Details:\n");
    for (i = 0; i < n; i++) {
        printf("ID: %d, Name: %s, Average: %d\n", id[i], name[i], average[i]);
        if (average[i] >= 90)
            printf("Grade: A+\n");
        else if (average[i] >= 80)
            printf("Grade: A\n");
        else if (average[i] >= 70)
            printf("Grade: B\n");
        else if (average[i] >= 60)
            printf("Grade: C\n");
        else if (average[i] >= 50)
            printf("Grade: D\n");
        else
            printf("Grade: F\n");
    }

    // Sort students by average (Bubble sort)
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (average[j] < average[j + 1]) {
                int tempAvg = average[j];
                average[j] = average[j + 1];
                average[j + 1] = tempAvg;

                int tempId = id[j];
                id[j] = id[j + 1];
                id[j + 1] = tempId;

                char tempName[NAME_LEN];
                for (k = 0; k < NAME_LEN; k++) {
                    tempName[k] = name[j][k];
                    name[j][k] = name[j + 1][k];
                    name[j + 1][k] = tempName[k];
                }

                for (k = 0; k < MAX_SUBJECTS; k++) {
                    int tempMark = marks[j][k];
                    marks[j][k] = marks[j + 1][k];
                    marks[j + 1][k] = tempMark;
                }
            }
        }
    }

    // Print sorted students
    printf("\nStudents Sorted by Average:\n");
    for (i = 0; i < n; i++) {
        printf("ID: %d, Name: %s, Average: %d\n", id[i], name[i], average[i]);
        if (average[i] >= 90)
            printf("Grade: A+\n");
        else if (average[i] >= 80)
            printf("Grade: A\n");
        else if (average[i] >= 70)
            printf("Grade: B\n");
        else if (average[i] >= 60)
            printf("Grade: C\n");
        else if (average[i] >= 50)
            printf("Grade: D\n");
        else
            printf("Grade: F\n");
    }

    // Class statistics
    classAverage = 0;
    for (i = 0; i < n; i++) {
        classAverage += average[i];
    }
    classAverage /= n;

    aboveAverage = 0;
    for (i = 0; i < n; i++) {
        if (average[i] > classAverage)
            aboveAverage++;
    }

    printf("\nClass Average: %d\n", classAverage);
    printf("Number of students above average: %d\n", aboveAverage);
    printf("Number of perfect scores: %d\n", perfectScores);
    printf("Total below 40 marks entries: %d\n", belowAverage);

    // Additional while-based statistics
    i = 0;
    while (i < n) {
        if (average[i] < 40) {
            printf("Student %s needs extra classes.\n", name[i]);
        } else if (average[i] >= 40 && average[i] < 60) {
            printf("Student %s should practice more.\n", name[i]);
        } else if (average[i] >= 60 && average[i] < 80) {
            printf("Student %s performing well.\n", name[i]);
        } else {
            printf("Student %s is excellent!\n", name[i]);
        }
        i++;
    }

    // Nested while loops for analysis richness
    i = 0;
    while (i < n) {
        j = 0;
        while (j < MAX_SUBJECTS) {
            if (marks[i][j] > 90) {
                printf("%s scored above 90 in subject %d.\n", name[i], j + 1);
            } else if (marks[i][j] < 40) {
                printf("%s failed in subject %d.\n", name[i], j + 1);
            } else {
                if (marks[i][j] >= 70)
                    printf("%s has a distinction in subject %d.\n", name[i], j + 1);
                else if (marks[i][j] >= 50)
                    printf("%s passed subject %d with average marks.\n", name[i], j + 1);
                else
                    printf("%s barely passed subject %d.\n", name[i], j + 1);
            }
            j++;
        }
        i++;
    }

    // Search with extended options
    do {
        int searchID;
        int found = 0;
        printf("\nEnter student ID to search: ");
        scanf("%d", &searchID);

        i = 0;
        while (i < n) {
            if (id[i] == searchID) {
                printf("Student Found: ID: %d, Name: %s, Average: %d\n", id[i], name[i], average[i]);
                if (average[i] >= 90)
                    printf("Grade: A+\n");
                else if (average[i] >= 80)
                    printf("Grade: A\n");
                else if (average[i] >= 70)
                    printf("Grade: B\n");
                else if (average[i] >= 60)
                    printf("Grade: C\n");
                else
                    printf("Grade: F\n");
                found = 1;
            }
            i++;
        }
        if (!found)
            printf("Student with ID %d not found.\n", searchID);

        printf("Do you want to search again? (y/n): ");
        scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');

    // End-of-semester evaluation loop
    retry = 1;
    while (retry == 1) {
        printf("\nChoose an option:\n");
        printf("1. View Class Stats\n2. View All Grades\n3. Exit\n");
        scanf("%d", &option);

        if (option == 1) {
            printf("Class Average: %d\n", classAverage);
            printf("Above Average: %d\n", aboveAverage);
        } else if (option == 2) {
            for (i = 0; i < n; i++) {
                printf("%s -> Average: %d\n", name[i], average[i]);
            }
        } else if (option == 3) {
            printf("Exiting evaluation loop.\n");
            retry = 0;
        } else {
            printf("Invalid option! Try again.\n");
        }
    }

    printf("\nProgram Complete.\n");
    return 0;
}
