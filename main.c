#include <stdio.h>
#include "track.h"

int main() {
    Database db;
    initDatabase(&db); // Создаем пустую базу

    //загружаем данные из файла при запуске
    loadFromFile(&db, "database.txt");

    int choice;
    do {
        printf("\n===== БАЗА ДАННЫХ ТРЕКОВ (SPOTIFY) =====\n");
        printf("1. Вывести все треки на экран\n");
        printf("2. Добавить новый трек\n");
        printf("3. Поиск треков (исполнитель/год)\n");
        printf("4. Удалить трек по ID\n");
        printf("5. Редактировать трек по ID\n");
        printf("6. Сохранить базу в файл\n");
        printf("0. Выход\n");
        printf("=========================================\n");
        printf("Выберите действие: ");
        
        scanf("%d", &choice);
        getchar(); // Очищаем буфер

        switch (choice) {
            case 1: printTracks(&db); break;
            case 2: addTrack(&db); break;
            case 3: searchTracks(&db); break;
            case 4: deleteTrack(&db); break;
            case 5: editTrack(&db); break;
            case 6: saveToFile(&db, "database.txt"); break;
            case 0:
                saveToFile(&db, "database.txt");
                freeDatabase(&db);
                printf("Выход из программы.\n");
                break;
            default: printf("Неверный выбор.\n");
        }
    } while (choice != 0);

    return 0;
}
