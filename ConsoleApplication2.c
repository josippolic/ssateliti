#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX (10+1)

typedef struct {
    char imePlanete[MAX];
    float minDistance;
    float maxDistance;
    float masa;
    float trajanje;
    float period;
    int temperatura;
    int brojSatelita;
} planete;

/* Vraca ime prvog satelita planete ili "-" ako ne postoji */
char* prvi_satelit(char planet[MAX]) {
    FILE* satelitiTxt = fopen("sateliti.txt", "r");
    if (!satelitiTxt) {
        printf("Greska: ne mogu otvoriti sateliti.txt\n");
        return NULL;
    }

    char ime_planeta[MAX];
    char* ime_satelita = (char*)malloc(MAX * sizeof(char));

    while (fscanf(satelitiTxt, "%[^#]#%s\n", ime_planeta, ime_satelita) == 2) {
        if (strcmp(ime_planeta, planet) == 0) {
            fclose(satelitiTxt);
            return ime_satelita;
        }
    }

    fclose(satelitiTxt);
    strcpy(ime_satelita, "-");
    return ime_satelita;
}

int main() {
    float m;
    int i, br;

    printf("Unesi masu: ");
    scanf("%f", &m);

    FILE* planetiDat = fopen("planeti.dat", "rb");
    if (!planetiDat) {
        printf("Greska: ne mogu otvoriti planeti.dat\n");
        return 1;
    }

    fseek(planetiDat, 0, SEEK_END);
    br = ftell(planetiDat) / sizeof(planete);
    rewind(planetiDat);

    planete* planet = (planete*)malloc(br * sizeof(planete));
    if (!planet) {
        printf("Greska: alokacija memorije\n");
        fclose(planetiDat);
        return 1;
    }

    FILE* output = fopen("mala_masa.txt", "w");
    if (!output) {
        printf("Greska: ne mogu napraviti mala_masa.txt\n");
        free(planet);
        fclose(planetiDat);
        return 1;
    }

    for (i = 0; i < br; i++) {
        fread(&planet[i], sizeof(planete), 1, planetiDat);

        if (planet[i].masa < m) {
            char* sat = prvi_satelit(planet[i].imePlanete);

            fprintf(output, "%s#%.3f#%d#%s\n",
                planet[i].imePlanete,
                planet[i].masa,
                planet[i].brojSatelita,
                sat ? sat : "-");

            if (sat) free(sat);
        }
    }

    free(planet);
    fclose(output);
    fclose(planetiDat);

    printf("Gotovo! Provjeri mala_masa.txt\n");
    return 0;
}
