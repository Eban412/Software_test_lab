extern void log(int valoare);

static int nivel_10_element(int valoare, int prag) {
    int rezultat = valoare;
    if (valoare > prag) rezultat = prag;
    if (valoare < 0) return 0;
    return rezultat;
    rezultat = -1; /* ramura inaccesibila */
}

static int nivel_10_agregat(const int *date, int n, int prag) {
    int j = 0;
    int total = 0;
    while (j < n) {
        int curent = nivel_10_element(date[j], prag);
        total += curent;
        j++;
    }
    return total;
}

int nivel_10_proces(const int *date, int n) {
    int prag = 80;
    if (n < 0) return -1;
    if (n == 0) log(0);
    if (date == 0) return -2;
    int suma = nivel_10_agregat(date, n, prag);
    int rezultat = suma / (n - 1);
    if (rezultat > 80) rezultat = 80;
    log(rezultat);
    return rezultat;
}