#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

// Структура для демонстрації серіалізації та запису у файл
typedef struct {
    int id;
    char name[50];
    float average;
} Student;

// ==========================================
// 1. РОБОТА З ТЕКСТОВИМИ ФАЙЛАМИ (stdio)
// ==========================================
void writeTextFile(const char* filename, const Student* arr, int n) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Помилка відкриття текстового файлу для запису");
        return;
    }
    
    for (int i = 0; i < n; i++) {
        // Форматований запис у файл
        fprintf(file, "%d %s %.2f\n", arr[i].id, arr[i].name, arr[i].average);
    }
    
    fclose(file);
    printf("Дані успішно збережено у текстовий файл: %s\n", filename);
}

void readTextFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Помилка відкриття текстового файлу для читання");
        return;
    }
    
    printf("Зчитування з текстового файлу %s:\n", filename);
    Student s;
    // Форматований ввід з файлу
    while (fscanf(file, "%d %49s %f", &s.id, s.name, &s.average) == 3) {
        printf("ID: %d | Ім'я: %-15s | Бал: %.2f\n", s.id, s.name, s.average);
    }
    
    fclose(file);
}


// ==========================================
// 2. РОБОТА З БІНАРНИМИ ФАЙЛАМИ (Серіалізація)
// ==========================================
void writeBinaryFile(const char* filename, const Student* arr, int n) {
    FILE* file = fopen(filename, "wb"); // 'wb' - write binary
    if (!file) {
        perror("Помилка відкриття бінарного файлу для запису");
        return;
    }
    
    // Серіалізація масиву структур - прямий запис пам'яті у файл
    size_t written = fwrite(arr, sizeof(Student), n, file);
    if (written < n) {
        printf("Попередження: записано не всі дані.\n");
    }
    
    fclose(file);
    printf("Серіалізовано %zu записів у бінарний файл: %s\n", written, filename);
}

void readBinaryFile(const char* filename) {
    FILE* file = fopen(filename, "rb"); // 'rb' - read binary
    if (!file) {
        perror("Помилка відкриття бінарного файлу для читання");
        return;
    }
    
    printf("Зчитування з бінарного файлу %s (десеріалізація):\n", filename);
    Student s;
    // Десеріалізація структур - зчитування порцій пам'яті
    while (fread(&s, sizeof(Student), 1, file) == 1) {
        printf("ID: %d | Ім'я: %-15s | Бал: %.2f\n", s.id, s.name, s.average);
    }
    
    fclose(file);
}


// ==========================================
// 3. РОБОТА З ФАЙЛОВИМИ ДЕСКРИПТОРАМИ (Low-level)
// ==========================================
void lowLevelIO(const char* filename) {
    // 1. ЗАПИС (write)
    // O_WRONLY - запис, O_CREAT - створити якщо не існує, O_TRUNC - очистити
    // 0644 - права доступу rw-r--r--
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Помилка відкриття файлу через дескриптор (запис)");
        return;
    }
    
    const char* message = "Привіт! Це тестове повідомлення для низькорівневого запису.\nМова С, Лабораторна 4.\n";
    ssize_t bytes_written = write(fd, message, strlen(message));
    
    if (bytes_written < 0) {
        perror("Помилка функції write");
    } else {
        printf("Успішно записано %zd байт через низькорівневий I/O у файл %s\n", bytes_written, filename);
    }
    close(fd);

    // 2. ЧИТАННЯ (read)
    // O_RDONLY - тільки для читання
    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Помилка відкриття файлу через дескриптор (читання)");
        return;
    }
    
    char buffer[256];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1); // Залишаємо місце для '\0'
    
    if (bytes_read < 0) {
        perror("Помилка функції read");
    } else {
        buffer[bytes_read] = '\0'; // Гарантуємо завершення рядка
        printf("\nЗчитано %zd байт через низькорівневий I/O:\n", bytes_read);
        printf("------------------------------------------\n");
        printf("%s", buffer);
        printf("------------------------------------------\n");
    }
    close(fd);
}


// ==========================================
// ГОЛОВНА ФУНКЦІЯ ДЛЯ ДЕМОНСТРАЦІЇ
// ==========================================
int main() {
    // Масив даних для тестування
    Student students[] = {
        {101, "Олександр", 95.5},
        {102, "Марія", 88.0},
        {103, "Іван", 76.4},
        {104, "Олена", 91.2}
    };
    int n = sizeof(students) / sizeof(students[0]);

    const char* txtFile = "students_data.txt";
    const char* binFile = "students_data.bin";
    const char* lowLevelFile = "lowlevel_data.txt";

    // 1. Текстові файли
    printf("==========================================\n");
    printf("1. РОБОТА З ТЕКСТОВИМИ ФАЙЛАМИ (stdio)\n");
    printf("==========================================\n");
    writeTextFile(txtFile, students, n);
    printf("\n");
    readTextFile(txtFile);

    // 2. Бінарні файли (Серіалізація)
    printf("\n==========================================\n");
    printf("2. РОБОТА З БІНАРНИМИ ФАЙЛАМИ (Серіалізація)\n");
    printf("==========================================\n");
    writeBinaryFile(binFile, students, n);
    printf("\n");
    readBinaryFile(binFile);

    // 3. Низькорівневий I/O (Low-level)
    printf("\n==========================================\n");
    printf("3. РОБОТА З ФАЙЛОВИМИ ДЕСКРИПТОРАМИ (Low-level)\n");
    printf("==========================================\n");
    lowLevelIO(lowLevelFile);

    return 0;
}
