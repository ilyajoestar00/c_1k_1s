#include <app.h>
#include <stdio.h>
#include <math.h>

#define DATA_FILE "weather.dat"
#define TEXT_FILE "weather.txt"
#define EPS 0.0001f

typedef struct {
    char date[11];
    float temperature;
    float humidity;
    float pressure;
    float windSpeed;
} Weather;

void printRecord(Weather w) {
    printf("%-12s %8.2f %8.2f %10.2f %8.2f\n",
        w.date, w.temperature, w.humidity, w.pressure, w.windSpeed);
}

int chooseField(void) {
    int choice;

    printf("\nOberit pokaznyk:\n");
    printf("1 - temperatura\n");
    printf("2 - volohist\n");
    printf("3 - tysk\n");
    printf("Vash vybir: ");

    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 3) {
        printf("Nepravylnyi vybir.\n");
        return 0;
    }

    return choice;
}

float getValue(Weather w, int field) {
    if (field == 1) return w.temperature;
    if (field == 2) return w.humidity;
    return w.pressure;
}

void addRecord(void) {
    Weather w;
    FILE* file;

    printf("Data (DD.MM.RRRR): ");
    if (scanf("%10s", w.date) != 1) return;

    printf("Temperatura: ");
    if (scanf("%f", &w.temperature) != 1) return;

    printf("Volohist: ");
    if (scanf("%f", &w.humidity) != 1) return;

    printf("Tysk: ");
    if (scanf("%f", &w.pressure) != 1) return;

    printf("Shvydkist vitru: ");
    if (scanf("%f", &w.windSpeed) != 1) return;

    file = fopen(DATA_FILE, "ab");
    if (file == NULL) {
        printf("Ne vdalosia vidkryty binarnyi fail.\n");
        return;
    }

    fwrite(&w, sizeof(Weather), 1, file);
    fclose(file);
    printf("Zapys dodano.\n");
}

void showRecords(void) {
    Weather w;
    FILE* file = fopen(DATA_FILE, "rb");
    int count = 0;

    if (file == NULL) {
        printf("Fail z danymy shche ne stvoreno.\n");
        return;
    }

    printf("\nData          Temp.   Volohist      Tysk    Viter\n");
    while (fread(&w, sizeof(Weather), 1, file) == 1) {
        printRecord(w);
        count++;
    }

    fclose(file);
    if (count == 0) printf("Fail porozhnii.\n");
}

void searchDays(void) {
    Weather w;
    FILE* file;
    int field, found = 0;
    float limit;

    field = chooseField();
    if (field == 0) return;

    printf("Vvedit hranychne znachennia: ");
    if (scanf("%f", &limit) != 1) return;

    file = fopen(DATA_FILE, "rb");
    if (file == NULL) {
        printf("Fail z danymy ne znaideno.\n");
        return;
    }

    printf("\nZapysy, de pokaznyk ne perevyshchuie %.2f:\n", limit);
    printf("Data          Temp.   Volohist      Tysk    Viter\n");

    while (fread(&w, sizeof(Weather), 1, file) == 1) {
        if (getValue(w, field) <= limit) {
            printRecord(w);
            found++;
        }
    }

    fclose(file);
    if (found == 0) printf("Takykh zapysiv nemaie.\n");
}

void calculateProbability(void) {
    Weather w;
    FILE* file;
    int field, total = 0, matches = 0;
    float target;

    field = chooseField();
    if (field == 0) return;

    printf("Vvedit znachennia dlia perevirky: ");
    if (scanf("%f", &target) != 1) return;

    file = fopen(DATA_FILE, "rb");
    if (file == NULL) {
        printf("Fail z danymy ne znaideno.\n");
        return;
    }

    while (fread(&w, sizeof(Weather), 1, file) == 1) {
        total++;
        if (fabsf(getValue(w, field) - target) < EPS) {
            matches++;
        }
    }

    fclose(file);

    if (total == 0) {
        printf("U faili nemaie zapysiv.\n");
        return;
    }

    printf("Kilkist zbigiv: %d z %d.\n", matches, total);
    printf("Imovirnist: %.4f (%.2f%%).\n",
        (float)matches / total, 100.0f * matches / total);
}

void importFromText(void) {
    Weather w;
    FILE* textFile = fopen(TEXT_FILE, "r");
    FILE* binaryFile;
    int count = 0;

    if (textFile == NULL) {
        printf("Ne vdalosia vidkryty %s.\n", TEXT_FILE);
        return;
    }

    binaryFile = fopen(DATA_FILE, "ab");
    if (binaryFile == NULL) {
        printf("Ne vdalosia vidkryty binarnyi fail.\n");
        fclose(textFile);
        return;
    }

    while (fscanf(textFile, "%10s %f %f %f %f",
        w.date, &w.temperature, &w.humidity,
        &w.pressure, &w.windSpeed) == 5) {
        fwrite(&w, sizeof(Weather), 1, binaryFile);
        count++;
    }

    fclose(textFile);
    fclose(binaryFile);

    printf("Importovano zapysiv: %d.\n", count);
}

int main(void) {
    int choice;

    do {
        printf("\n--- OBLIK POHODY (ZAVDANNIA 3.7) ---\n");
        printf("1 - Dodaty zapys\n");
        printf("2 - Poshuk dniv za zadanoiu mezheiu\n");
        printf("3 - Obchyslyty imovirnist znachennia\n");
        printf("4 - Import z tekstovoho failu\n");
        printf("5 - Pokazaty vsi zapysy\n");
        printf("0 - Vykhid\n");
        printf("Vash vybir: ");

        if (scanf("%d", &choice) != 1) {
            printf("Pomylka vvedennia.\n");
            break;
        }

        switch (choice) {
        case 1:
            addRecord();
            break;
        case 2:
            searchDays();
            break;
        case 3:
            calculateProbability();
            break;
        case 4:
            importFromText();
            break;
        case 5:
            showRecords();
            break;
        case 0:
            printf("Robotu zaversheno.\n");
            break;
        default:
            printf("Nemaie takoho punktu meniu.\n");
        }
    } while (choice != 0);

    return 0;
}