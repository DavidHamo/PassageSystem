#include <stdio.h>

#include "access_system.h"
#include "input.h"

static void show_menu(void)
{
    printf("\n");
    printf("=================================\n");
    printf("         PASSAGESYSTEM\n");
    printf("=================================\n");
    printf("1. Öppna dörren på distans\n");
    printf("2. Lista alla kort\n");
    printf("3. Lägg till nytt kort\n");
    printf("4. Ändra kortbehörighet\n");
    printf("5. Simulera kortskanning\n");
    printf("0. Avsluta\n");
    printf("=================================\n");
}

int main(void)
{
    AccessSystem system;

    if (!initialize_system(&system)) {
        return 1;
    }

    int running = 1;

    printf("Välkommen till passagesystemet!\n");

    while (running) {

        show_menu();

        int choice;

        if (!read_int("Välj ett alternativ: ", &choice)) {
            printf("\nIngen mer inmatning. Avslutar programmet.\n");
            break;
        }

        switch (choice) {

            case 1:
                open_door();
                break;

            case 2:
                list_cards(&system);
                break;

            case 3:
                add_card(&system);
                break;

            case 4:
                change_authorization(&system);
                break;

            case 5:
                scan_card(&system);
                break;

            case 0:
                printf("\nProgrammet avslutas.\n");
                running = 0;
                break;

            default:
                printf("\nOgiltigt menyval. Försök igen.\n");
                break;
        }
    }

    free_system(&system);

    printf("Minnet har frigjorts. Hej då!\n");

    return 0;
}