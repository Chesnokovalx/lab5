#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "track.h"


void load_TR(track_list *list, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return;

    int id, duration, year;
    float rating;
    char title[100], artist[100], album[100];

    while (fscanf(f, "%i %s %s %s %i %i %f",
                  &id, title, artist, album, &duration, &year, &rating) == 7) {
        add_TR(list, id, title, artist, album, duration, year, rating);
    }
    fclose(f);
}


void save_TR(track_list *list, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return;

    track *curr = list->fr;
    while (curr != NULL) {
        fprintf(f, "%i %s %s %s %i %i %.2f\n",
                curr->id, curr->title, curr->artist, curr->album,
                curr->duration, curr->year, curr->rating);
        curr = curr->next;
    }
    fclose(f);
}


void free_TR(track_list *list) {
    track *curr = list->fr;
    while (curr != NULL) {
        track *temp = curr;
        curr = curr->next;
        free(temp);
    }
    list->fr = NULL;
    list->lt = NULL;
    list->n = 0;
}


void add_TR(track_list *list, int id, const char *title, const char *artist,
            const char *album, int duration, int year, float rating) {
    track *new_item = (track*)malloc(sizeof(track));
    new_item->id = id;
    strcpy(new_item->title, title);
    strcpy(new_item->artist, artist);
    strcpy(new_item->album, album);
    new_item->duration = duration;
    new_item->year = year;
    new_item->rating = rating;
    new_item->next = NULL;

    if (list->fr == NULL) {
        new_item->prev = NULL;
        list->fr = new_item;
        list->lt = new_item;
    } else {
        new_item->prev = list->lt;
        list->lt->next = new_item;
        list->lt = new_item;
    }
    list->n++;
}


void print_TR(track_list *list) {
    if (list->fr == NULL) {
        printf("No data.\n");
        return;
    }
    track *curr = list->fr;
    printf("\nTrack list\n");

    while (curr != NULL) {
        printf("ID: %-3i | %-20s | Artist: %-20s | Album: %-20s | %i sec | %i | %.1f/5\n",
               curr->id, curr->title, curr->artist, curr->album,
               curr->duration, curr->year, curr->rating);
        curr = curr->next;
    }
    printf("\n");
}


void del_TR(track_list *list, int index) {
    if (index < 0 || index >= list->n) {
        printf("Incorrect index.\n");
        return;
    }

    track *curr = list->fr;
    for (int i = 0; i < index; i++) {
        curr = curr->next;
    }

    if (curr->prev) curr->prev->next = curr->next;
    else list->fr = curr->next;

    if (curr->next) curr->next->prev = curr->prev;
    else list->lt = curr->prev;

    free(curr);
    list->n--;
    printf("Delete successfully.\n");
}


void edit_TR(track_list *list) {
    if (list->fr == NULL) {
        printf("No data.\n");
        return;
    }

    int index;
    printf("Enter the number to edit: ");
    while (getchar() != '\n');
    scanf("%i", &index);          // было "&i" — исправлено на "%i"
    index--;

    if (index < 0 || index >= list->n) {
        printf("Incorrect index.\n");
        return;
    }

    track *curr = list->fr;
    for (int i = 0; i < index; i++) curr = curr->next;

    int choice = -1;
    while (choice != 0) {
        printf("\n Edit track \n");
        printf("1. Title   (current: %s)\n", curr->title);
        printf("2. Artist  (current: %s)\n", curr->artist);
        printf("3. Album   (current: %s)\n", curr->album);
        printf("4. Duration(current: %i sec)\n", curr->duration);
        printf("5. Year    (current: %i)\n", curr->year);
        printf("6. Rating  (current: %.1f)\n", curr->rating);
        printf("0. Finish editing\n");
        printf("What do you want to change: ");
        while (getchar() != '\n');
        scanf("%i", &choice);

        if (choice == 1) {
            printf("Enter new title: ");    scanf("%s", curr->title);
        } else if (choice == 2) {
            printf("Enter new artist: ");   scanf("%s", curr->artist);
        } else if (choice == 3) {
            printf("Enter new album: ");    scanf("%s", curr->album);
        } else if (choice == 4) {
            printf("Enter new duration: "); scanf("%i", &curr->duration);
        } else if (choice == 5) {
            printf("Enter new year: ");     scanf("%i", &curr->year);
        } else if (choice == 6) {
            printf("Enter new rating: ");   scanf("%f", &curr->rating);
        } else if (choice == 0) {
            printf("Editing is complete.\n");
        }
    }
}


void search_TR(track_list *list) {
    int choice;
    printf("Search\n 1. By artist\n 2. By album\n Your choice: ");
    scanf("%i", &choice);

    track *curr = list->fr;
    int found = 0;

    if (choice == 1) {
        char artist[100];
        printf("Enter artist: ");
        scanf("%s", artist);

        while (curr != NULL) {
            if (strcmp(curr->artist, artist) == 0) {
                printf("Found: ID: %-3i | %-20s | %-20s | %-20s | %i sec | %i | %.1f/5\n",
                       curr->id, curr->title, curr->artist, curr->album,
                       curr->duration, curr->year, curr->rating);
                found = 1;
            }
            curr = curr->next;
        }
    } else if (choice == 2) {
        char album[100];
        printf("Enter album: "); scanf("%s", album);

        while (curr != NULL) {
            if (strcmp(curr->album, album) == 0) {
                printf("Found: ID: %-3i | %-20s | %-20s | %-20s | %i sec | %i | %.1f/5\n",
                       curr->id, curr->title, curr->artist, curr->album,
                       curr->duration, curr->year, curr->rating);
                found = 1;
            }
            curr = curr->next;
        }
    }

    if (!found) printf("No matches found.\n");
}
