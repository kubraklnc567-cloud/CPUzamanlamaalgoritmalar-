#include <stdio.h>

#define MAX 10      /* en fazla surec sayisi */
#define GMAX 200    /* Gantt'ta en fazla blok sayisi */

/* ---- Global degiskenler (sadece Gantt tarafi) ---- */
int g_surec[GMAX];  /* blogun sureci (0 tabanli), bosta ise -1 */
int g_bas[GMAX];    /* blogun baslangic zamani */
int g_son[GMAX];    /* blogun bitis zamani */
int g_sayi;         /* simdiye kadar eklenen blok sayisi */
int g_baglam;       /* baglam degisimi sayisi */
int g_sonSurec;     /* en son calisan surec (-1 = henuz yok) */

/* Yazan: Ad Soyad
   Global Gantt degiskenlerini ve sayaclari sifirlar.
   Her algoritmadan once cagrilir. */
void sifirla() {
    int i;
    for (i = 0; i < GMAX; i++) {
        g_surec[i] = 0;
        g_bas[i] = 0;
        g_son[i] = 0;
    }
    g_sayi = 0;
    g_baglam = 0;
    g_sonSurec = -1;
}

/* Yazan: Ad Soyad
   Gantt'a bir blok ekler. surec = -1 ise bosta blogudur.
   Onceki surec blogundan farkli bir surec geliyorsa baglam
   degisimini 1 artirir. Ilk surec ve bosta bloklari sayilmaz. */
void blokEkle(int surec, int bas, int son) {
    if (g_sayi >= GMAX) {
        return;
    }
    if (surec != -1) {
        if (g_sonSurec != -1 && g_sonSurec != surec) {
            g_baglam++;
        }
        g_sonSurec = surec;
    }
    g_surec[g_sayi] = surec;
    g_bas[g_sayi] = bas;
    g_son[g_sayi] = son;
    g_sayi++;
}

/* Yazan: Ad Soyad
   Gantt bloklarini [P1 0-5] ve [BOS 18-20] bicimiyle yazar.
   Her satirda en fazla 6 blok bulunur. */
void ganttYaz() {
    int i;
    for (i = 0; i < g_sayi; i++) {
        if (g_surec[i] == -1) {
            printf("[BOS %d-%d] ", g_bas[i], g_son[i]);
        } else {
            printf("[P%d %d-%d] ", g_surec[i] + 1, g_bas[i], g_son[i]);
        }
        if ((i + 1) % 6 == 0 || i == g_sayi - 1) {
            printf("\n");
        }
    }
}

/* Yazan: Ad Soyad
   Her surec icin donus ve bekleme suresini hesaplar.
   Paralel diziler: ayni indeks ayni surece aittir.
   donus ve bekleme dizileri adresle gectigi icin main'dekiler dolar. */
void hesapla(int n, int gelis[], int cpu[], int bitis[],
             int donus[], int bekleme[]) {
    int i;
    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }
}

/* Yazan: Ad Soyad
   Ortalama bekleme ve ortalama donus suresini hesaplar.
   return tek deger dondurebildigi icin iki sonucu da pointer
   parametrelerle (ortBek, ortDon) cagiranin degiskenlerine yazar. */
void ortalamalar(int n, int bekleme[], int donus[],
                 float *ortBek, float *ortDon) {
    int i;
    int topBek = 0;
    int topDon = 0;
    for (i = 0; i < n; i++) {
        topBek = topBek + bekleme[i];
        topDon = topDon + donus[i];
    }
    *ortBek = (float)topBek / n;
    *ortDon = (float)topDon / n;
}

/* Yazan: Ad Soyad
   Sonuc tablosunu surec numarasi sirasiyla yazar. */
void tabloYaz(int n, int gelis[], int cpu[], int bitis[],
              int donus[], int bekleme[]) {
    int i;
    printf("Surec  Gelis  CPU  Bitis  Donus  Bekleme\n");
    for (i = 0; i < n; i++) {
        printf("P%-5d %-6d %-4d %-6d %-6d %d\n",
               i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }
}

/* Yazan: Ad Soyad
   Algoritma basligini yazar. static sayac, fonksiyon her
   cagrildiginda sifirlanmaz; kapsami fonksiyonun ici, omru
   programin sonuna kadardir. */
void baslikYaz(char isim[]) {
    static int sayac = 0;
    sayac++;
    printf("\n=== %d. Algoritma: %s ===\n", sayac, isim);
}

/* Yazan: Ad Soyad
   Ortalama bekleme ve ortalama donusu ve baglam degisimini yazar.
   Ortalamalar DEGERLE gecer: fonksiyon sadece okur, degistirmez.
   (ortalamalar fonksiyonu ise ayni degerleri pointer ile doldurur.) */
void ozetYaz(float ortBek, float ortDon) {
    printf("Ortalama bekleme: %.2f\n", ortBek);
    printf("Ortalama donus  : %.2f\n", ortDon);
    printf("Baglam degisimi : %d\n", g_baglam);
}

/* Yazan: Ad Soyad
   FCFS: surecleri gelis zamanina gore (esitse numarasi kucuk olan
   once) siralar ve her birini kesintisiz sonuna kadar calistirir.
   Gelis dizisini bozmamak icin dizilmis numaralar ayri sira[]
   dizisinde tutulur. bitis[] adresle gectigi icin main'deki dizi dolar. */
void fcfs(int n, int gelis[], int cpu[], int bitis[]) {
    int sira[MAX];
    int i, j, gecici, p;
    int saat = 0;

    for (i = 0; i < n; i++) {
        sira[i] = i;
    }
    /* kabarcik siralamasi: sadece gelise bakilir; esit gelis varsa
       eleman yer degistirmedigi icin numarasi kucuk olan onde kalir */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (gelis[sira[j]] > gelis[sira[j + 1]]) {
                gecici = sira[j];
                sira[j] = sira[j + 1];
                sira[j + 1] = gecici;
            }
        }
    }

    for (i = 0; i < n; i++) {
        p = sira[i];
        if (saat < gelis[p]) {              /* kimse gelmedi: bosta */
            blokEkle(-1, saat, gelis[p]);
            saat = gelis[p];
        }
        blokEkle(p, saat, saat + cpu[p]);
        saat = saat + cpu[p];
        bitis[p] = saat;
    }
}

/* Yazan: Ad Soyad
   Surecleri okur ve algoritmalari calistirir. SJF, Round Robin ve
   karsilastirma sonraki adimlarda eklenecek. */
int main() {
    int n, quantum, i;
    int gelis[MAX], cpu[MAX], bitis[MAX], donus[MAX], bekleme[MAX];
    float ortBek, ortDon;

    printf("Surec sayisi (en fazla %d): ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX) {
        printf("Gecersiz surec sayisi.\n");
        return 1;
    }
    printf("Zaman dilimi (quantum): ");
    scanf("%d", &quantum);
    if (quantum < 1) {
        printf("Zaman dilimi en az 1 olmali.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("P%d gelis ve cpu suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &cpu[i]);
        if (gelis[i] < 0 || cpu[i] < 1) {
            printf("Gelis en az 0, cpu suresi en az 1 olmali.\n");
            return 1;
        }
    }

    /* ---- 1. FCFS ---- */
    sifirla();
    baslikYaz("FCFS");
    fcfs(n, gelis, cpu, bitis);
    ganttYaz();
    hesapla(n, gelis, cpu, bitis, donus, bekleme);
    tabloYaz(n, gelis, cpu, bitis, donus, bekleme);
    ortalamalar(n, bekleme, donus, &ortBek, &ortDon);
    ozetYaz(ortBek, ortDon);

    return 0;
}
