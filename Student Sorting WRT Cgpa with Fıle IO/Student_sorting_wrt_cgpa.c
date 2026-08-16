#include <stdio.h>
#include "Student_sorting_wrt_cgpa.h"
#define MAX 200

int main() {
    STUDENT ceng140_student[MAX], temp;
    FILE *out, *in;
    int index=0, i,j;
    in = fopen("students.txt", "r");
    out = fopen("students_sorted.txt", "w");
    if (in == NULL || out ==NULL) {
        printf("Error! File not found.\n");
        return 1;
    }
    while (fscanf(in, "%d %s %lf", &ceng140_student[index].student_id,
                                    ceng140_student[index].student_name,
                                    &ceng140_student[index].cgpa) == 3) {
        index++;
                                    }
    fclose(in);
    for (i=0;i<index-1;i++) {
        for (j=0;j<index-1;j++) {
            if (ceng140_student[j].cgpa < ceng140_student[j+1].cgpa) {
                temp = ceng140_student[j];
                ceng140_student[j] = ceng140_student[j+1];
                ceng140_student[j+1]= temp;
            }
        }
    }
    for (i=0;i<index;i++) {
        fprintf(out, "%d %s %.2f\n", ceng140_student[i].student_id,
                                    ceng140_student[i].student_name,
                                    ceng140_student[i].cgpa);
    }
    fclose(out);
    return 0;
}