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

/* Yazan: Kübra Feyza Kılınç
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

/* Yazan: Kübra Feyza Kılınç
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

/* Yazan: Kübra Feyza Kılınç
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

/* Yazan: İpek Yavuz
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

/* Yazan: İpek Yavuz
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

/* Yazan: İpek Yavuz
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

/* Yazan: Kübra Feyza Kılınç
   Algoritma basligini yazar. static sayac, fonksiyon her
   cagrildiginda sifirlanmaz; kapsami fonksiyonun ici, omru
   programin sonuna kadardir. */
void baslikYaz(char isim[]) {
    static int sayac = 0;
    sayac++;
    printf("\n=== %d. Algoritma: %s ===\n", sayac, isim);
}

/* Yazan: İpek Yavuz
   Ortalama bekleme ve ortalama donusu ve baglam degisimini yazar.
   Ortalamalar DEGERLE gecer: fonksiyon sadece okur, degistirmez.
   (ortalamalar fonksiyonu ise ayni degerleri pointer ile doldurur.) */
void ozetYaz(float ortBek, float ortDon) {
    printf("Ortalama bekleme: %.2f\n", ortBek);
    printf("Ortalama donus  : %.2f\n", ortDon);
    printf("Baglam degisimi : %d\n", g_baglam);
}

/* Yazan: Kübra Feyza Kılınç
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

/* Yazan: İpek Yavuz
   SJF (kesintisiz): CPU her bosaldiginda, gelmis ve bitmemis
   surecler arasindan CPU suresi en kisa olani secer ve sonuna kadar
   calistirir. Esitlikte gelisi erken olan, o da esitse numarasi
   kucuk olan secilir. bitti[] hangi sureclerin bittigini tutar
   (bitti[i] ile gelis[i], cpu[i], bitis[i] ayni surece aittir). */
void sjf(int n, int gelis[], int cpu[], int bitis[]) {
    int bitti[MAX];
    int i, p, enErken;
    int saat = 0;
    int kalan = n;

    for (i = 0; i < n; i++) {
        bitti[i] = 0;
    }

    while (kalan > 0) {
        /* gelmis ve bitmemis surecler arasindan en kisa olani bul */
        p = -1;
        for (i = 0; i < n; i++) {
            if (bitti[i] == 0 && gelis[i] <= saat) {
                if (p == -1 || cpu[i] < cpu[p] ||
                    (cpu[i] == cpu[p] && gelis[i] < gelis[p])) {
                    p = i;
                }
            }
        }

        if (p == -1) {
            /* kimse gelmedi: saati en erken gelise ilerlet, bosta ekle */
            enErken = -1;
            for (i = 0; i < n; i++) {
                if (bitti[i] == 0 &&
                    (enErken == -1 || gelis[i] < gelis[enErken])) {
                    enErken = i;
                }
            }
            blokEkle(-1, saat, gelis[enErken]);
            saat = gelis[enErken];
        } else {
            blokEkle(p, saat, saat + cpu[p]);
            saat = saat + cpu[p];
            bitis[p] = saat;
            bitti[p] = 1;
            kalan--;
        }
    }
}

/* Yazan: Kübra Feyza Kılınç ve İpek Yavuz
   Round Robin (tur tabanli): surecler P1, P2, ..., Pn, P1, ...
   sirasiyla dolasilir. Sirasi gelen surec gelmisse ve bitmemisse
   en fazla quantum kadar calisir, degilse atlanir. Bir turda hicbir
   surec calismadiysa saat bitmemis sureclerin en erken gelisine
   ilerletilir, bosta blogu eklenir ve yeni tur P1'den baslar.
   cpu[] adresle geldigi icin dogrudan azaltilirsa main'deki veri
   bozulur; bu yuzden kalan sureler ayri kalanSure[] dizisinde tutulur.
   quantum ise DEGERLE gecer. */
void roundRobin(int n, int quantum, int gelis[], int cpu[], int bitis[]) {
    int kalanSure[MAX];
    int i, sure, enErken, calisti;
    int saat = 0;
    int kalan = n;

    for (i = 0; i < n; i++) {
        kalanSure[i] = cpu[i];
    }

    while (kalan > 0) {
        calisti = 0;
        for (i = 0; i < n; i++) {
            if (kalanSure[i] > 0 && gelis[i] <= saat) {
                if (kalanSure[i] < quantum) {
                    sure = kalanSure[i];
                } else {
                    sure = quantum;
                }
                blokEkle(i, saat, saat + sure);
                saat = saat + sure;
                kalanSure[i] = kalanSure[i] - sure;
                calisti = 1;
                if (kalanSure[i] == 0) {
                    bitis[i] = saat;
                    kalan--;
                }
            }
        }

        if (calisti == 0) {
            /* bu turda kimse calismadi: en erken gelise atla, bosta ekle */
            enErken = -1;
            for (i = 0; i < n; i++) {
                if (kalanSure[i] > 0 &&
                    (enErken == -1 || gelis[i] < gelis[enErken])) {
                    enErken = i;
                }
            }
            blokEkle(-1, saat, gelis[enErken]);
            saat = gelis[enErken];
        }
    }
}

/* Yazan: Kübra Feyza Kılınç ve İpek Yavuz
   Uc algoritmanin ortalama bekleme surelerini yan yana yazar ve en
   dusuk olani belirtir. Esitlikte FCFS, SJF, Round Robin sirasiyla
   ilk olan secilir (bunun icin sadece "<" kullanilir, "<=" degil).
   Degerler DEGERLE gecer: fonksiyon sadece okur. */
void karsilastir(float bekFcfs, float bekSjf, float bekRr) {
    float enDusuk = bekFcfs;
    int en = 0;

    if (bekSjf < enDusuk) {
        enDusuk = bekSjf;
        en = 1;
    }
    if (bekRr < enDusuk) {
        enDusuk = bekRr;
        en = 2;
    }

    printf("\n=== Karsilastirma (ortalama bekleme) ===\n");
    printf("FCFS        : %.2f\n", bekFcfs);
    printf("SJF         : %.2f\n", bekSjf);
    printf("Round Robin : %.2f\n", bekRr);
    if (en == 0) {
        printf("En dusuk: FCFS (%.2f)\n", enDusuk);
    } else if (en == 1) {
        printf("En dusuk: SJF (%.2f)\n", enDusuk);
    } else {
        printf("En dusuk: Round Robin (%.2f)\n", enDusuk);
    }
}

/* Yazan: Kübra Feyza Kılınç ve İpek Yavuz
   Surecleri okur, uc algoritmayi sirayla calistirir ve sonunda
   ortalama bekleme surelerini karsilastirir. */
int main() {
    int n, quantum, i;
    int gelis[MAX], cpu[MAX], bitis[MAX], donus[MAX], bekleme[MAX];
    float ortBek, ortDon;
    float bekFcfs, bekSjf, bekRr;   /* karsilastirma icin saklanir */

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
    bekFcfs = ortBek;

    /* ---- 2. SJF ---- */
    sifirla();
    baslikYaz("SJF");
    sjf(n, gelis, cpu, bitis);
    ganttYaz();
    hesapla(n, gelis, cpu, bitis, donus, bekleme);
    tabloYaz(n, gelis, cpu, bitis, donus, bekleme);
    ortalamalar(n, bekleme, donus, &ortBek, &ortDon);
    ozetYaz(ortBek, ortDon);
    bekSjf = ortBek;

    /* ---- 3. Round Robin ---- */
    sifirla();
    baslikYaz("Round Robin");
    roundRobin(n, quantum, gelis, cpu, bitis);
    ganttYaz();
    hesapla(n, gelis, cpu, bitis, donus, bekleme);
    tabloYaz(n, gelis, cpu, bitis, donus, bekleme);
    ortalamalar(n, bekleme, donus, &ortBek, &ortDon);
    ozetYaz(ortBek, ortDon);
    bekRr = ortBek;

    /* ---- Karsilastirma ---- */
    karsilastir(bekFcfs, bekSjf, bekRr);

    return 0;
}
