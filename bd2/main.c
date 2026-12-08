// APL121 Бие даалт 2
// Машины бүртгэл ба хязгаарлалт (Бие даалт 1-ийн тэгш, сондгой өдрийг өргөжүүлсэн)

#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char dugaar[20];
    char ezemshigch[50];
    char mark[50];
    int zorchil;
} Car;

// prototype-ууд
void showMenu();
int readNumber(int min, int max);
void readText(char text[], int size);
int checkDugaar(char dugaar[]);
void loadFile(Car cars[], int *n);
void saveFile(Car cars[], int n);
void addCar(Car cars[], int *n);
void printCars(Car cars[], int n);
int searchCar(Car cars[], int n, char dugaar[]);
void filterDay(Car cars[], int n);
void sortCars(Car cars[], int n);
void addZorchil(Car cars[], int n);
int totalZorchil(Car cars[], int n);

int main() {
    Car cars[MAX];
    int n = 0;
    int songolt;
    char dugaar[20];
    int index;

    loadFile(cars, &n);

    do {
        showMenu();
        songolt = readNumber(0, 7);
        switch (songolt) {
            case 1: addCar(cars, &n); break;
            case 2: printCars(cars, n); break;
            case 3:
                printf("Hailt hiih dugaar: ");
                readText(dugaar, 20);
                index = searchCar(cars, n, dugaar);
                if (index == -1) printf("Oldsongui!\n");
                else printCars(&cars[index], 1);
                break;
            case 4: filterDay(cars, n); break;
            case 5: sortCars(cars, n); printCars(cars, n); break;
            case 6: addZorchil(cars, n); break;
            case 7: printf("Niit zorchil: %d\n", totalZorchil(cars, n)); break;
            case 0: saveFile(cars, n); printf("Hadgallaa. Bayartai!\n"); break;
        }
    } while (songolt != 0);

    return 0;
}

void showMenu() {
    printf("\n----- MASHINII BURTGEL -----\n");
    printf("1. Mashin nemeh\n");
    printf("2. Buh mashiniig harah\n");
    printf("3. Dugaaraar haih\n");
    printf("4. Onoodor yavah erhtei mashin\n");
    printf("5. Zorchloor eremblekh\n");
    printf("6. Zorchil nemeh\n");
    printf("7. Niit zorchil\n");
    printf("0. Garah\n");
    printf("Songolt: ");
}

// too unshina, buruu oruulbal dahin asuuna
int readNumber(int min, int max) {
    int x;
    int result;
    while (1) {
        result = scanf("%d", &x);
        if (result == EOF) return 0;      // Ctrl+D darsan bol garna
        while (getchar() != '\n');        // buferiig tseverlene
        if (result == 1 && x >= min && x <= max) {
            return x;
        }
        printf("Buruu utga! %d-%d hoorond too oruulna uu: ", min, max);
    }
}

// muriig unshina (zaitai ner unshij chadna)
void readText(char text[], int size) {
    while (1) {
        if (fgets(text, size, stdin) == NULL) {   // Ctrl+D
            strcpy(text, "-");
            return;
        }
        if (text[strlen(text) - 1] == '\n') {
            text[strlen(text) - 1] = '\0';
        }
        if (strlen(text) > 0 && strchr(text, ';') == NULL) {
            return;
        }
        printf("Hooson baij bolohgui, ';' hereglej bolohgui. Dahin oruul: ");
    }
}

// ehnii 4 temdegt too baih yostoi, jishee 1234UBA
int checkDugaar(char dugaar[]) {
    int i;
    if (strlen(dugaar) < 5) return 0;
    for (i = 0; i < 4; i++) {
        if (dugaar[i] < '0' || dugaar[i] > '9') return 0;
    }
    return 1;
}

void loadFile(Car cars[], int *n) {
    FILE *f = fopen("data/cars.txt", "r");
    if (f == NULL) {
        printf("Fail oldsongui, hoosnoor ehellee.\n");
        return;
    }
    while (*n < MAX && fscanf(f, " %19[^;];%49[^;];%49[^;];%d",
            cars[*n].dugaar, cars[*n].ezemshigch, cars[*n].mark, &cars[*n].zorchil) == 4) {
        (*n)++;
    }
    fclose(f);
    printf("%d mashin achaallaa.\n", *n);
}

void saveFile(Car cars[], int n) {
    int i;
    FILE *f = fopen("data/cars.txt", "w");
    if (f == NULL) {
        printf("Fail neej chadsangui!\n");
        return;
    }
    for (i = 0; i < n; i++) {
        fprintf(f, "%s;%s;%s;%d\n", cars[i].dugaar, cars[i].ezemshigch, cars[i].mark, cars[i].zorchil);
    }
    fclose(f);
}

void addCar(Car cars[], int *n) {
    if (*n >= MAX) {
        printf("Burtgel duursen!\n");
        return;
    }
    printf("Dugaar (jishee 1234UBA): ");
    readText(cars[*n].dugaar, 20);
    while (checkDugaar(cars[*n].dugaar) == 0 || searchCar(cars, *n, cars[*n].dugaar) != -1) {
        printf("Buruu esvel burtgeltei dugaar baina. Dahin oruul: ");
        readText(cars[*n].dugaar, 20);
    }
    printf("Ezemshigch: ");
    readText(cars[*n].ezemshigch, 50);
    printf("Mark: ");
    readText(cars[*n].mark, 50);
    printf("Zorchliin too: ");
    cars[*n].zorchil = readNumber(0, 1000);
    (*n)++;
    printf("Nemegdlee!\n");
}

void printCars(Car cars[], int n) {
    int i;
    if (n == 0) {
        printf("Burtgel hooson.\n");
        return;
    }
    printf("Dugaar\t\tEzemshigch\tMark\t\tZorchil\n");
    for (i = 0; i < n; i++) {
        printf("%s\t\t%s\t%s\t%d\n", cars[i].dugaar, cars[i].ezemshigch, cars[i].mark, cars[i].zorchil);
    }
}

// oldvol index, oldohgui bol -1
int searchCar(Car cars[], int n, char dugaar[]) {
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(cars[i].dugaar, dugaar) == 0) {
            return i;
        }
    }
    return -1;
}

// Bie daalt 1-iin logik: dugaariin suuliin too tegsh bol tegsh odor yavna
void filterDay(Car cars[], int n) {
    int odor, i, suuliin;
    int count = 0;
    printf("Onoodor sariin hed ve (1-31): ");
    odor = readNumber(1, 31);
    for (i = 0; i < n; i++) {
        suuliin = cars[i].dugaar[3] - '0';
        if (suuliin % 2 == odor % 2) {
            printf("%s\t%s\n", cars[i].dugaar, cars[i].ezemshigch);
            count++;
        }
    }
    printf("Niit %d mashin yavah erhtei.\n", count);
}

// bubble sort, zorchil ihees baga ruu
void sortCars(Car cars[], int n) {
    int i, j;
    Car temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (cars[j].zorchil < cars[j + 1].zorchil) {
                temp = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = temp;
            }
        }
    }
}

void addZorchil(Car cars[], int n) {
    char dugaar[20];
    int index;
    printf("Dugaar: ");
    readText(dugaar, 20);
    index = searchCar(cars, n, dugaar);
    if (index == -1) {
        printf("Oldsongui!\n");
    } else {
        cars[index].zorchil++;
        printf("Zorchil nemegdlee. Odoo %d.\n", cars[index].zorchil);
    }
}

// recursive funkts
int totalZorchil(Car cars[], int n) {
    if (n == 0) return 0;
    return cars[n - 1].zorchil + totalZorchil(cars, n - 1);
}
