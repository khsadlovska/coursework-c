#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Опис структури для зберігання даних про студента
struct Student {
    char name[50];
    char surname[50];
    char group[10];
    float average;
};

// Функція для введення даних студентів
void inputStudents(struct Student* arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nСтудент %d:\n", i + 1);
        printf("Ім'я: ");
        scanf("%49s", arr[i].name);
        printf("Прізвище: ");
        scanf("%49s", arr[i].surname);
        printf("Група: ");
        scanf("%9s", arr[i].group);
        printf("Середній бал: ");
        scanf("%f", &arr[i].average);
    }
}

// Функція для виведення даних всіх студентів
void printStudents(const struct Student* arr, int n) {
    printf("\nСписок студентів:\n");
    printf("%-15s %-15s %-10s %-15s\n", "Ім'я", "Прізвище", "Група", "Середній бал");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-15s %-15s %-10s %-15.2f\n", arr[i].name, arr[i].surname, arr[i].group, arr[i].average);
    }
}

// Функція для сортування масиву структур за середнім балом (за спаданням)
void sortByAverage(struct Student* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i].average < arr[j].average) {
                struct Student temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// Функція для пошуку студентів за групою
void findByGroup(const struct Student* arr, int n, const char* group) {
    printf("\nРезультати пошуку для групи %s:\n", group);
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].group, group) == 0) {
            printf("%s %s, бал: %.2f\n", arr[i].name, arr[i].surname, arr[i].average);
            found = 1;
        }
    }
    if (!found) {
        printf("Студентів у цій групі не знайдено.\n");
    }
}

int main() {
    int n;

    printf("Введіть кількість студентів: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Помилка вводу. Кількість студентів має бути додатним числом.\n");
        return 1;
    }

    // Динамічне виділення пам'яті для масиву структур
    struct Student* students = (struct Student*)malloc(n * sizeof(struct Student));
    if (students == NULL) {
        printf("Помилка виділення пам'яті!\n");
        return 1;
    }

    // Введення даних
    inputStudents(students, n);

    // Виведення даних
    printStudents(students, n);

    // Сортування записів за середнім балом (спадання)
    printf("\n--- Сортування за середнім балом ---");
    sortByAverage(students, n);
    printStudents(students, n);

    // Пошук студентів за групою
    char searchGroup[10];
    printf("\nВведіть назву групи для пошуку: ");
    scanf("%9s", searchGroup);
    findByGroup(students, n, searchGroup);

    // Звільнення динамічної пам'яті
    free(students);

    return 0;
}
