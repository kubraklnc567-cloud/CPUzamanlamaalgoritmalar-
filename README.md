# CPU Zamanlama Algoritmaları Simülatörü (C)

Bu program, işletim sistemlerindeki üç temel CPU zamanlama algoritmasını aynı süreç kümesi üzerinde çalıştırır ve sonuçlarını karşılaştırır:

1. **FCFS** (First Come First Served)
2. **SJF** (Shortest Job First, kesintisiz / non-preemptive)
3. **Round Robin** (tur tabanlı, kuantum ile)

Her algoritma için Gantt şeması, sonuç tablosu, ortalama bekleme/dönüş süresi ve bağlam değişimi sayısı yazdırılır. Sonunda üç algoritmanın ortalama bekleme süreleri karşılaştırılır.

## Özellikler

- En fazla 10 süreç desteği (`MAX`)
- Boşta (idle) süre desteği: hiçbir süreç gelmemişse Gantt'ta `[BOS ...]` bloğu görünür
- Gantt şeması çıktısı (`[P1 0-5]` biçiminde, satır başına en fazla 6 blok)
- Süreç başına dönüş ve bekleme süresi tablosu
- Ortalama bekleme ve ortalama dönüş süresi
- Bağlam değişimi (context switch) sayısı
- Üç algoritmanın karşılaştırması ve en iyisinin belirtilmesi

## Derleme ve Çalıştırma

```bash
gcc -o zamanlama main.c
./zamanlama
```

(Dosya adı farklıysa `main.c` yerine kendi dosya adını yaz.)

## Girdi

Program çalışınca sırasıyla şunları ister:

| Girdi | Açıklama | Kısıt |
|---|---|---|
| Süreç sayısı | Kaç süreç olacağı | 1 – 10 |
| Zaman dilimi (quantum) | Round Robin için | en az 1 |
| Her süreç için `gelis cpu` | Geliş zamanı ve CPU süresi (aralarında boşluk) | geliş ≥ 0, cpu ≥ 1 |

Geçersiz girişte program hata mesajı verip çıkar.

## Örnek Çalıştırma

Girdi:

```
Surec sayisi (en fazla 10): 3
Zaman dilimi (quantum): 2
P1 gelis ve cpu suresi: 0 5
P2 gelis ve cpu suresi: 1 3
P3 gelis ve cpu suresi: 2 1
```

Beklenen çıktının özeti:

```
=== 1. Algoritma: FCFS ===
[P1 0-5] [P2 5-8] [P3 8-9]
Ortalama bekleme: 3.33
Ortalama donus  : 6.33
Baglam degisimi : 2

=== 2. Algoritma: SJF ===
[P1 0-5] [P3 5-6] [P2 6-9]
Ortalama bekleme: 2.67
Ortalama donus  : 5.67
Baglam degisimi : 2

=== 3. Algoritma: Round Robin ===
[P1 0-2] [P2 2-4] [P3 4-5] [P1 5-7] [P2 7-8] [P1 8-9]
Ortalama bekleme: 3.33
Ortalama donus  : 6.33
Baglam degisimi : 5

=== Karsilastirma (ortalama bekleme) ===
FCFS        : 3.33
SJF         : 2.67
Round Robin : 3.33
En dusuk: SJF (2.67)
```

## Hesaplama Formülleri

- **Dönüş süresi** = Bitiş zamanı − Geliş zamanı
- **Bekleme süresi** = Dönüş süresi − CPU süresi

## Algoritmaların Çalışma Mantığı

**FCFS:** Süreçler geliş zamanına göre sıralanır (eşitse numarası küçük olan önce). Her süreç kesintisiz sonuna kadar çalışır. Sıralama, `gelis[]` dizisi bozulmasın diye ayrı bir `sira[]` dizisinde yapılır.

**SJF (kesintisiz):** CPU boşaldığında, gelmiş ve bitmemiş süreçler arasından CPU süresi en kısa olan seçilir. Eşitlikte geliş zamanı erken olan, o da eşitse numarası küçük olan seçilir.

**Round Robin:** Süreçler P1, P2, …, Pn sırasıyla dolaşılır. Sırası gelen süreç gelmişse ve bitmemişse en fazla `quantum` kadar çalışır, aksi halde atlanır. Bir turda hiçbir süreç çalışmadıysa saat, bitmemiş süreçlerin en erken geliş zamanına ilerletilir ve boşta bloğu eklenir. Kalan süreler, `cpu[]` bozulmasın diye ayrı `kalanSure[]` dizisinde tutulur.

## Bağlam Değişimi Nasıl Sayılır?

Gantt'a bir blok eklenirken, bir önceki çalışan süreçten **farklı** bir süreç geliyorsa sayaç 1 artar. İlk süreç ve boşta blokları sayılmaz.

## Kod Yapısı

| Fonksiyon | Görev |
|---|---|
| `sifirla()` | Global Gantt değişkenlerini ve sayaçları sıfırlar |
| `blokEkle()` | Gantt'a blok ekler, bağlam değişimini sayar |
| `ganttYaz()` | Gantt şemasını yazdırır |
| `hesapla()` | Dönüş ve bekleme sürelerini hesaplar |
| `ortalamalar()` | Ortalamaları pointer parametrelerle döndürür |
| `tabloYaz()` | Sonuç tablosunu yazdırır |
| `baslikYaz()` | Algoritma başlığını yazar (`static` sayaç kullanır) |
| `ozetYaz()` | Ortalamaları ve bağlam değişimini yazar (değerle geçiş) |
| `fcfs()`, `sjf()`, `roundRobin()` | Zamanlama algoritmaları |
| `karsilastir()` | Üç algoritmanın ortalama bekleme süresini karşılaştırır |
| `main()` | Girdiyi okur, algoritmaları sırayla çalıştırır |

## Kullanılan C Kavramları

- Diziler ve paralel diziler (aynı indeks aynı sürece ait)
- Fonksiyonlara dizi geçirme (adresle) ve değerle geçirme
- Pointer parametre ile birden fazla sonuç döndürme (`ortalamalar`)
- Global değişkenler (Gantt tarafı) ve `static` yerel değişken (`baslikYaz`)
- `#define` ile sabit tanımlama
- Kabarcık sıralaması (bubble sort)

## Notlar ve Sınırlamalar

- Round Robin, klasik "hazır kuyruğu" yerine süreçleri numara sırasıyla dolaşan bir tur mantığıyla çalışır; bu yüzden sonuçlar kuyruk tabanlı bir uygulamadan farklı çıkabilir.
- Gantt'ta en fazla 200 blok tutulur (`GMAX`); aşılırsa fazla bloklar eklenmez.
- Karşılaştırmada eşitlik durumunda sırasıyla FCFS, SJF, Round Robin'den ilk gelen seçilir.

## Geliştiriciler

- Kübra Feyza Kılınç
- İpek Yavuz
