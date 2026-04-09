#include "arbore_binar.h"

int main() {
    Nod* rad = NULL;
    int optiune;
    char modelCautat[STR];
    Nod* gasit = NULL;

    do {
        printf("\n================ MENIU ================\n");
        printf("1. Crearea arborelui binar in mod interactiv\n");
        printf("2. Afisarea informatiei despre noduri\n");
        printf("3. Cautarea nodului in arbore\n");
        printf("4. Modificarea informatiei unui nod\n");
        printf("5. Determinarea numarului de noduri\n");
        printf("6. Determinarea inaltimii arborelui\n");
        printf("7. Eliberarea memoriei alocate pentru arbore\n");
        printf("0. Iesirea din program\n");
        printf("Alegeti optiunea: ");
        scanf("%d", &optiune);
        clearInputBuffer();

        switch (optiune) {
            case 1:
                if (rad != NULL) {
                    printf("Exista deja un arbore. Se elibereaza mai intai memoria veche...\n");
                    elibereazaArbore(&rad);
                }
                rad = creareArboreInteractive();
                printf("Arbore creat cu succes.\n");
                break;

            case 2: {
                int subop;
                printf("\n1. Afisare in latime (coada)\n");
                printf("2. Afisare in adancime (stiva)\n");
                printf("Alegeti varianta: ");
                scanf("%d", &subop);
                clearInputBuffer();

                if (subop == 1)
                    afisareLatime(rad);
                else if (subop == 2)
                    afisareAdancime(rad);
                else
                    printf("Optiune invalida.\n");
                break;
            }

            case 3: {
                int subop;
                if (rad == NULL) {
                    printf("Arborele este gol.\n");
                    break;
                }

                printf("Introduceti modelul cautat: ");
                fgets(modelCautat, STR, stdin);
                modelCautat[strcspn(modelCautat, "\n")] = '\0';

                printf("\n1. Cautare in latime\n");
                printf("2. Cautare in adancime\n");
                printf("Alegeti varianta: ");
                scanf("%d", &subop);
                clearInputBuffer();

                if (subop == 1)
                    gasit = cautaNodLatime(rad, modelCautat);
                else if (subop == 2)
                    gasit = cautaNodAdancime(rad, modelCautat);
                else {
                    printf("Optiune invalida.\n");
                    break;
                }

                if (gasit) {
                    printf("\nNod gasit:\n");
                    printf("Adresa nod curent: %p\n", (void*)gasit);
                    printf("Adresa fiu stang : %p\n", (void*)gasit->st);
                    printf("Adresa fiu drept : %p\n", (void*)gasit->dr);
                    afiseazaComputer(gasit->info);
                } else {
                    printf("Nodul nu a fost gasit.\n");
                }
                break;
            }

            case 4:
                if (rad == NULL) {
                    printf("Arborele este gol.\n");
                    break;
                }

                printf("Introduceti modelul nodului ce trebuie modificat: ");
                fgets(modelCautat, STR, stdin);
                modelCautat[strcspn(modelCautat, "\n")] = '\0';

                if (modificaNod(rad, modelCautat))
                    printf("Modificare realizata cu succes.\n");
                else
                    printf("Nodul nu a fost gasit.\n");
                break;

            case 5: {
                int subop;
                if (rad == NULL) {
                    printf("Numar noduri: 0\n");
                    break;
                }

                printf("\n1. Numarare in latime\n");
                printf("2. Numarare in adancime\n");
                printf("Alegeti varianta: ");
                scanf("%d", &subop);
                clearInputBuffer();

                if (subop == 1)
                    printf("Numarul de noduri = %d\n", numarNoduriLatime(rad));
                else if (subop == 2)
                    printf("Numarul de noduri = %d\n", numarNoduriAdancime(rad));
                else
                    printf("Optiune invalida.\n");
                break;
            }

            case 6:
                printf("Inaltimea arborelui = %d\n", inaltimeArbore(rad));
                break;

            case 7:
                elibereazaArbore(&rad);
                break;

            case 0:
                elibereazaArbore(&rad);
                printf("Iesire din program.\n");
                break;

            default:
                printf("Optiune invalida!\n");
        }

    } while (optiune != 0);

    return 0;
}