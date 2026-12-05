#include <stdio.h>
#include "track.h"

int main()
{
    track_list list;
    list.lt = NULL;
    list.fr = NULL;
    list.n = 0;
    int choice = -1;

    load_TR(&list, "tracks.txt");
    while (choice != 0) {
        printf("\n1. Display all tracks\n");
        printf("2. Add track\n");
        printf("3. Delete track\n");
        printf("4. Edit track\n");
        printf("5. Found track\n");
        printf("6. Save\n");
        printf("0. Exit\n");
        printf("\nYour choice: ");
        scanf("%i", &choice);
        printf("\n");

        if (choice == 1) {
            print_TR(&list);
        } else if (choice == 2) {
            int id, duration, year;
            float rating;
            char title[100], artist[100], album[100];

            printf("Enter id : ");       scanf("%i", &id);
            printf("Enter title : ");    scanf("%s", title);
            printf("Enter artist : ");   scanf("%s", artist);
            printf("Enter album : ");    scanf("%s", album);
            printf("Enter duration : "); scanf("%i", &duration);
            printf("Enter year : ");     scanf("%i", &year);
            printf("Enter rating : ");   scanf("%f", &rating);

            add_TR(&list, id, title, artist, album, duration, year, rating);
        } else if (choice == 3) {
            int index;
            printf("Which number to delete? "); scanf("%i", &index);
            del_TR(&list, index - 1);
        } else if (choice == 4) {
            edit_TR(&list);
        } else if (choice == 5) {
            search_TR(&list);
        } else if (choice == 6) {
            save_TR(&list, "tracks.txt");
            printf("Save successfully.\n");
        }
    }
    free_TR(&list);
    return 0;
}
