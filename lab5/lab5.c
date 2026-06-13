#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 10
#define FILE_NAME "workouts.txt"

typedef struct {
  int id;
  char date[15];
  char type[50];
  int duration;
  float distance;
  int calories;
} Workout;

void clear_buffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

int get_valid_int(const char *prompt) {
  int value;
  while (1) {
    printf("%s", prompt);
    if (scanf("%d", &value) != 1) {
      printf("Помилка: введено некоректне значення. Будь ласка, введіть ціле "
             "число.\n");
      clear_buffer();
    } else {
      clear_buffer();
      return value;
    }
  }
}

float get_valid_float(const char *prompt) {
  float value;
  while (1) {
    printf("%s", prompt);
    if (scanf("%f", &value) != 1) {
      printf(
          "Помилка: введено некоректне значення. Будь ласка, введіть число.\n");
      clear_buffer();
    } else {
      clear_buffer();
      return value;
    }
  }
}

void get_valid_string(const char *prompt, char *buffer, int max_len) {
  printf("%s", prompt);
  fgets(buffer, max_len, stdin);
  size_t len = strlen(buffer);
  if (len > 0 && buffer[len - 1] == '\n') {
    buffer[len - 1] = '\0';
  } else {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
      ;
  }
}

void add_workout(Workout **workouts, int *workout_count, int *capacity) {
  if (*workout_count >= *capacity) {
    *capacity *= 2;
    Workout *temp = realloc(*workouts, (*capacity) * sizeof(Workout));
    if (!temp) {
      printf("Помилка: не вдалося виділити пам'ять.\n");
      return;
    }
    *workouts = temp;
  }

  Workout new_workout;
  new_workout.id =
      (*workout_count > 0) ? (*workouts)[*workout_count - 1].id + 1 : 1;

  get_valid_string("Введіть дату (РРРР-ММ-ДД): ", new_workout.date,
                   sizeof(new_workout.date));
  get_valid_string("Введіть тип тренування: ", new_workout.type,
                   sizeof(new_workout.type));

  new_workout.duration = get_valid_int("Введіть тривалість (у хвилинах): ");
  new_workout.distance =
      get_valid_float("Введіть дистанцію (у км, 0 якщо немає): ");
  new_workout.calories = get_valid_int("Введіть спалені калорії: ");

  (*workouts)[*workout_count] = new_workout;
  (*workout_count)++;
  printf("Тренування успішно додано!\n");
}

void view_workouts(const Workout workouts[], int workout_count) {
  if (workout_count == 0) {
    printf("Список тренувань порожній.\n");
    return;
  }

  printf("\n--- Журнал тренувань ---\n");
  printf("%-5s | %-12s | %-20s | %-12s | %-10s | %-10s\n", "ID", "Дата", "Тип",
         "Трив.(хв)", "Дист.(км)", "Калорії");
  printf("---------------------------------------------------------------------"
         "-----------------\n");
  for (int i = 0; i < workout_count; i++) {
    printf("%-5d | %-12s | %-20s | %-12d | %-10.2f | %-10d\n", workouts[i].id,
           workouts[i].date, workouts[i].type, workouts[i].duration,
           workouts[i].distance, workouts[i].calories);
  }
  printf("---------------------------------------------------------------------"
         "-----------------\n");
}

void update_workout(Workout workouts[], int workout_count) {
  if (workout_count == 0) {
    printf("Список тренувань порожній.\n");
    return;
  }

  int id = get_valid_int("Введіть ID тренування для оновлення: ");
  int found_index = -1;

  for (int i = 0; i < workout_count; i++) {
    if (workouts[i].id == id) {
      found_index = i;
      break;
    }
  }

  if (found_index == -1) {
    printf("Тренування з ID %d не знайдено.\n", id);
    return;
  }

  printf("Оновлення даних для тренування ID %d:\n", id);
  get_valid_string(
      "Введіть нову дату (РРРР-ММ-ДД): ", workouts[found_index].date,
      sizeof(workouts[found_index].date));
  get_valid_string("Введіть новий тип тренування: ", workouts[found_index].type,
                   sizeof(workouts[found_index].type));
  workouts[found_index].duration =
      get_valid_int("Введіть нову тривалість (у хвилинах): ");
  workouts[found_index].distance =
      get_valid_float("Введіть нову дистанцію (у км, 0 якщо немає): ");
  workouts[found_index].calories =
      get_valid_int("Введіть нові спалені калорії: ");

  printf("Дані тренування успішно оновлено!\n");
}

void delete_workout(Workout workouts[], int *workout_count) {
  if (*workout_count == 0) {
    printf("Список тренувань порожній.\n");
    return;
  }

  int id = get_valid_int("Введіть ID тренування для видалення: ");
  int found_index = -1;

  for (int i = 0; i < *workout_count; i++) {
    if (workouts[i].id == id) {
      found_index = i;
      break;
    }
  }

  if (found_index == -1) {
    printf("Тренування з ID %d не знайдено.\n", id);
    return;
  }

  for (int i = found_index; i < *workout_count - 1; i++) {
    workouts[i] = workouts[i + 1];
  }

  (*workout_count)--;
  printf("Тренування успішно видалено!\n");
}

void save_data(const Workout workouts[], int workout_count,
               const char *filename) {
  FILE *file = fopen(filename, "w");
  if (!file) {
    printf("Помилка відкриття файлу для запису.\n");
    return;
  }

  for (int i = 0; i < workout_count; i++) {
    fprintf(file, "%d,%s,%s,%d,%.2f,%d\n", workouts[i].id, workouts[i].date,
            workouts[i].type, workouts[i].duration, workouts[i].distance,
            workouts[i].calories);
  }

  fclose(file);
  printf("Дані успішно збережено у файл %s.\n", filename);
}

void load_data(Workout **workouts, int *workout_count, int *capacity,
               const char *filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    printf("Файл %s не знайдено або помилка відкриття. Починаємо з порожнього "
           "списку.\n",
           filename);
    return;
  }

  *workout_count = 0;
  Workout temp_workout;
  while (fscanf(file, "%d,%14[^,],%49[^,],%d,%f,%d\n", &temp_workout.id,
                temp_workout.date, temp_workout.type, &temp_workout.duration,
                &temp_workout.distance, &temp_workout.calories) == 6) {
    if (*workout_count >= *capacity) {
      *capacity *= 2;
      Workout *temp = realloc(*workouts, (*capacity) * sizeof(Workout));
      if (!temp) {
        printf("Помилка: не вдалося виділити пам'ять.\n");
        break;
      }
      *workouts = temp;
    }
    (*workouts)[*workout_count] = temp_workout;
    (*workout_count)++;
  }

  fclose(file);
  if (*workout_count > 0) {
    printf("Завантажено %d записів з файлу %s.\n", *workout_count, filename);
  }
}

int main() {
  int capacity = INITIAL_CAPACITY;
  Workout *workouts = malloc(capacity * sizeof(Workout));
  if (!workouts) {
    printf("Помилка: не вдалося виділити пам'ять.\n");
    return 1;
  }
  int workout_count = 0;
  int choice;

  printf("--- Система \"Журнал тренувань / спорт-трекер\" ---\n");
  load_data(&workouts, &workout_count, &capacity, FILE_NAME);

  do {
    printf("\n--- Меню ---\n");
    printf("1. Додати тренування\n");
    printf("2. Переглянути всі тренування\n");
    printf("3. Оновити дані тренування\n");
    printf("4. Видалити тренування\n");
    printf("5. Зберегти дані у файл\n");
    printf("6. Завантажити дані з файлу\n");
    printf("0. Вихід\n");

    choice = get_valid_int("Оберіть дію: ");

    switch (choice) {
    case 1:
      add_workout(&workouts, &workout_count, &capacity);
      break;
    case 2:
      view_workouts(workouts, workout_count);
      break;
    case 3:
      update_workout(workouts, workout_count);
      break;
    case 4:
      delete_workout(workouts, &workout_count);
      break;
    case 5:
      save_data(workouts, workout_count, FILE_NAME);
      break;
    case 6:
      load_data(&workouts, &workout_count, &capacity, FILE_NAME);
      break;
    case 0:
      printf("Вихід з програми. Збереження даних...\n");
      save_data(workouts, workout_count, FILE_NAME);
      break;
    default:
      printf("Некоректний вибір. Спробуйте ще раз.\n");
    }
  } while (choice != 0);

  free(workouts);
  return 0;
}
