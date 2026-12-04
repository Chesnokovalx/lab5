#include "track.h"

// Функция для безопасного ввода строк
void readString(char* buffer, int max_len) {
    fgets(buffer, max_len, stdin);
    // Убираем символ перевода строки '\n', который добавляет fgets
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

//создаем пустой массив
void initDatabase(Database* db) {
    db->data = NULL;
    db->count = 0;
    db->capacity = 0;
}

// Добавление трека с автоматическим расширением памяти
void addTrack(Database* db) {
    // Если массив заполнен, расширяем его в 2 раза
    if (db->count >= db->capacity) {
        int new_capacity = (db->capacity == 0) ? 2 : db->capacity * 2;
        // перевыделяем память под новый размер
        Track* new_data = realloc(db->data, new_capacity * sizeof(Track));
        if (new_data == NULL) {
            printf("Ошибка выделения памяти!\n");
            return;
        }
        db->data = new_data;
        db->capacity = new_capacity;
    }

    Track* new_track = &db->data[db->count];
    new_track->id = db->count + 1; // ID просто по порядку

    printf("Введите название трека: ");
    readString(new_track->title, sizeof(new_track->title));

    printf("Введите исполнителя: ");
    readString(new_track->artist, sizeof(new_track->artist));

    printf("Введите жанр: ");
    readString(new_track->genre, sizeof(new_track->genre));

    printf("Введите год выпуска: ");
    scanf("%d", &new_track->year);
    getchar(); // Очищаем буфер от \n после ввода числа

    printf("Введите длительность (в секундах): ");
    scanf("%d", &new_track->duration);
    getchar();

    db->count++;
    printf("Трек успешно добавлен!\n");
}

// Вывод всех треков
void printTracks(const Database* db) {
    if (db->count == 0) {
        printf("База данных пуста.\n");
        return;
    }
    printf("\n--- Список треков ---\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d | Название: %s | Исполнитель: %s | Жанр: %s | Год: %d | Длительность: %d сек.\n",
               db->data[i].id, db->data[i].title, db->data[i].artist,
               db->data[i].genre, db->data[i].year, db->data[i].duration);
    }
    printf("---------------------\n");
}

// Поиск по 2 параметрам (исполнитель и год)
void searchTracks(const Database* db) {
    if (db->count == 0) {
        printf("База пуста, искать нечего.\n");
        return;
    }
    char search_artist[100];
    int search_year;
    
    printf("Введите исполнителя для поиска (или оставьте пустым, нажав Enter): ");
    readString(search_artist, sizeof(search_artist));
    
    printf("Введите год выпуска для поиска (или 0, чтобы пропустить): ");
    scanf("%d", &search_year);
    getchar();

    int found = 0;
    printf("\n--- Результаты поиска ---\n");
    for (int i = 0; i < db->count; i++) {
        int artist_match = (strlen(search_artist) == 0) || (strstr(db->data[i].artist, search_artist) != NULL);
        int year_match = (search_year == 0) || (db->data[i].year == search_year);

        if (artist_match && year_match) {
            printf("ID: %d | %s - %s (Год: %d)\n", db->data[i].id, db->data[i].artist, db->data[i].title, db->data[i].year);
            found++;
        }
    }
    if (found == 0) printf("Ничего не найдено.\n");
    else printf("Найдено треков: %d\n", found);
    printf("-------------------------\n");
}

// Удаление по ID
void deleteTrack(Database* db) {
    int id;
    printf("Введите ID трека для удаления: ");
    scanf("%d", &id);
    getchar();

    int index = -1;
    for (int i = 0; i < db->count; i++) {
        if (db->data[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Трек с таким ID не найден.\n");
        return;
    }

    // Сдвигаем все элементы после удаленного на одну позицию влево
    for (int i = index; i < db->count - 1; i++) {
        db->data[i] = db->data[i + 1];
    }
    db->count--;
    printf("Трек удален.\n");
}

// Редактирование по ID
void editTrack(Database* db) {
    int id;
    printf("Введите ID трека для редактирования: ");
    scanf("%d", &id);
    getchar();

    int index = -1;
    for (int i = 0; i < db->count; i++) {
        if (db->data[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Трек с таким ID не найден.\n");
        return;
    }

    Track* t = &db->data[index];
    printf("Текущее название: %s\n", t->title);
    printf("Новое название (Enter - оставить как есть): ");
    char temp[100];
    readString(temp, sizeof(temp));
    if (strlen(temp) > 0) strcpy(t->title, temp);

    printf("Текущий исполнитель: %s\n", t->artist);
    printf("Новый исполнитель (Enter - оставить как есть): ");
    readString(temp, sizeof(temp));
    if (strlen(temp) > 0) strcpy(t->artist, temp);

    printf("Текущий жанр: %s\n", t->genre);
    printf("Новый жанр (Enter - оставить как есть): ");
    readString(temp, sizeof(temp));
    if (strlen(temp) > 0) strcpy(t->genre, temp);

    printf("Текущий год: %d\n", t->year);
    printf("Новый год (0 - оставить как есть): ");
    int new_year;
    scanf("%d", &new_year); getchar();
    if (new_year != 0) t->year = new_year;

    printf("Текущая длительность: %d\n", t->duration);
    printf("Новая длительность (0 - оставить как есть): ");
    int new_dur;
    scanf("%d", &new_dur); getchar();
    if (new_dur != 0) t->duration = new_dur;

    printf("Трек успешно обновлен.\n");
}

// Освобождение памяти
void freeDatabase(Database* db) {
    if (db->data != NULL) {
        free(db->data);
        db->data = NULL;
    }
    db->count = 0;
    db->capacity = 0;
}

// Сохранение в файл
int saveToFile(const Database* db, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Ошибка открытия файла для записи!\n");
        return 0;
    }
    
    //записываем количество элементов
    fprintf(file, "%d\n", db->count);
    
    //записываем сами элементы
    for (int i = 0; i < db->count; i++) {
        fprintf(file, "%d\n%s\n%s\n%s\n%d\n%d\n",
                db->data[i].id, db->data[i].title, db->data[i].artist,
                db->data[i].genre, db->data[i].year, db->data[i].duration);
    }
    
    fclose(file);
    printf("База данных сохранена в файл %s\n", filename);
    return 1;
}

// Загрузка из файла
int loadFromFile(Database* db, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Файл не найден. Начинаем с пустой базы.\n");
        return 0;
    }

    // Очищаем текущую базу перед загрузкой
    freeDatabase(db);

    int count;
    if (fscanf(file, "%d\n", &count) != 1) {
        fclose(file);
        return 0; // Файл пустой или поврежден
    }

    // Выделяем память под все элементы сразу
    db->data = malloc(count * sizeof(Track));
    if (db->data == NULL && count > 0) {
        printf("Ошибка памяти при загрузке!\n");
        fclose(file);
        return 0;
    }
    
    db->capacity = count;
    db->count = count;

    for (int i = 0; i < count; i++) {
        // fscanf с %[^\n] читает строку до перевода строки
        fscanf(file, "%d\n", &db->data[i].id);
        fscanf(file, "%[^\n]\n", db->data[i].title);
        fscanf(file, "%[^\n]\n", db->data[i].artist);
        fscanf(file, "%[^\n]\n", db->data[i].genre);
        fscanf(file, "%d\n", &db->data[i].year);
        fscanf(file, "%d\n", &db->data[i].duration);
    }

    fclose(file);
    printf("База данных успешно загружена из %s. Треков: %d\n", filename, db->count);
    return 1;
}

