#include <app.h>

#define MAX_STUDENTS 100
#define SUBJECTS 5

typedef struct {
    int id;
    char name[60];
    char phone[20];
    char group[20];
    int grades[SUBJECTS];
    int debts;
} Student;

float getAverage(Student s) {
    int i, sum = 0;

    for (i = 0; i < SUBJECTS; i++) {
        sum += s.grades[i];
    }

    return (float)sum / SUBJECTS;
}

void addStudent(Student students[], int *count) {
    int i;

    if (*count >= MAX_STUDENTS) {
        printf("Masyv zapovnenyy.\n");
        return;
    }

    printf("Nomer studenta: ");
    if (scanf("%d", &students[*count].id) != 1) return;

    printf("PIB: ");
    scanf(" %59[^\n]", students[*count].name);

    printf("Telefon: ");
    scanf(" %19s", students[*count].phone);

    printf("Grupa: ");
    scanf(" %19s", students[*count].group);

    printf("Vvedit %d otsinok (vid 0 do 100):\n", SUBJECTS);
    for (i = 0; i < SUBJECTS; i++) {
        printf("Otsinka %d: ", i + 1);
        if (scanf("%d", &students[*count].grades[i]) != 1) return;
    }

    printf("Kilkist zaborhovanostey: ");
    if (scanf("%d", &students[*count].debts) != 1) return;

    (*count)++;
    printf("Studenta dodano.\n");
}

void showStudents(Student students[], int count) {
    int i, j;

    if (count == 0) {
        printf("Spysok studentiv porozhniy.\n");
        return;
    }

    printf("\nSpysok studentiv:\n");
    for (i = 0; i < count; i++) {
        printf("\nID: %d\n", students[i].id);
        printf("PIB: %s\n", students[i].name);
        printf("Telefon: %s\n", students[i].phone);
        printf("Grupa: %s\n", students[i].group);
        printf("Otsinok: ");
        for (j = 0; j < SUBJECTS; j++) {
            printf("%d ", students[i].grades[j]);
        }
        printf("\nSeredniy bal: %.2f\n", getAverage(students[i]));
        printf("Zaborhovanosti: %d\n", students[i].debts);
    }
}

void findStudent(Student students[], int count) {
    int id, i;

    printf("Vvedit ID studenta: ");
    if (scanf("%d", &id) != 1) return;

    for (i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("Znaydено: %s, grupa %s, seredniy bal %.2f\n",
                   students[i].name, students[i].group,
                   getAverage(students[i]));
            return;
        }
    }

    printf("Studenta z takym ID ne znaydено.\n");
}

void sortStudents(Student students[], int count) {
    int i, j;
    Student temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (getAverage(students[j]) < getAverage(students[j + 1])) {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    printf("Spysok vidsortovanо za serednim balom (vid bільшого do menшого).\n");
    showStudents(students, count);
}

void showScholarshipStudents(Student students[], int count) {
    int i, found = 0;

    printf("\nStudenty, yaki mozhut otrymaty stipendiyu:\n");
    for (i = 0; i < count; i++) {
        if (getAverage(students[i]) >= 75 && students[i].debts == 0) {
            printf("%s, grupa %s, seredniy bal %.2f\n",
                   students[i].name, students[i].group,
                   getAverage(students[i]));
            found++;
        }
    }

    if (found == 0) {
        printf("Takih studentiv nemaє.\n");
    }
}

int main(void) {
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    setlocale(LC_ALL, "");

    do {
        printf("\n--- OBROBKA STRUKTUR TA MASYVU STUDENTIV ---\n");
        printf("1 - Dodaty studenta\n");
        printf("2 - Pokazaty vseh studentiv\n");
        printf("3 - Znayti studenta za ID\n");
        printf("4 - Sortuvaty za serednim balom\n");
        printf("5 - Pokazaty studentiv dlya stipendii\n");
        printf("0 - Vyhid\n");
        printf("Vash vybіr: ");

        if (scanf("%d", &choice) != 1) {
            printf("Pomylka vvedennya.\n");
            break;
        }

        switch (choice) {
            case 1:
                addStudent(students, &count);
                break;
            case 2:
                showStudents(students, count);
                break;
            case 3:
                findStudent(students, count);
                break;
            case 4:
                sortStudents(students, count);
                break;
            case 5:
                showScholarshipStudents(students, count);
                break;
            case 0:
                printf("Robotu zaversheno.\n");
                break;
            default:
                printf("Nemaye takoho punktu menyu.\n");
        }
    } while (choice != 0);

    return 0;
}
