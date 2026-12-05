#ifndef TRACK_H
#define TRACK_H

typedef struct Track {
    int id;
    char title[100];
    char artist[100];
    char album[100];
    int duration;      // длительность в секундах
    int year;          // год выпуска
    float rating;      // рейтинг 0..5

    struct Track *next;
    struct Track *prev;
} track;

typedef struct {
    track *fr;
    track *lt;
    int n;
} track_list;

void load_TR(track_list *list, const char *filename);
void save_TR(track_list *list, const char *filename);
void free_TR(track_list *list);
void add_TR(track_list *list, int id, const char *title, const char *artist,
            const char *album, int duration, int year, float rating);
void print_TR(track_list *list);
void del_TR(track_list *list, int index);
void edit_TR(track_list *list);
void search_TR(track_list *list);

#endif // TRACK_H
