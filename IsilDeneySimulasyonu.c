#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0   // Suyun ozgul isisi (J/kg.K)

// Malzeme verileri (paralel diziler, 0 = Aluminyum ... 7 = Cam)
const char *malzemeler[MALZEME_SAYISI] = {
    "Aluminyum", "Bakir", "Demir", "Gumus",
    "Altin", "Kursun", "Titanyum", "Cam"
};
const double ozgul_isi[MALZEME_SAYISI]  = {900, 385, 450, 235, 129, 128, 523, 840};          // c (J/kg.K)
const double ozkutle[MALZEME_SAYISI]    = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500}; // rho (kg/m^3)
const double uzama_kat[MALZEME_SAYISI]  = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6}; // alfa (1/K)
const double iletkenlik[MALZEME_SAYISI] = {237, 401, 80, 429, 318, 35, 22, 1.0};             // k (W/m.K)

// Yardimci fonksiyonlar
void menuyu_goster(void);
double sayi_al(const char *mesaj);
double pozitif_al(const char *mesaj);
double sifirdan_farkli_al(const char *mesaj);
double *sonuc_dizisi_ayir(void);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void enleri_yazdir(const char **ad, const double *sonuc, const char *birim);
void sonuclari_yazdir(const char **ad, const double *sonuc, const char *etiket, const char *birim);

// Deney fonksiyonlari
void isi_miktari(const char **ad, const double *c, const double *m, const double *dT);
void sicaklik_degisimi(const char **ad, const double *c, const double *Q, const double *m);
void kutle_olcum(const char **ad, const double *rho, const double *V);
void isi_sigasi(const char **ad, const double *rho, const double *c, const double *V);
void boyca_uzama(const char **ad, const double *alfa, const double *L0, const double *dT);
void hacimce_genlesme(const char **ad, const double *alfa, const double *V0, const double *dT);
void isi_iletimi(const char **ad, const double *k, const double *A, const double *d,
                 const double *T1, const double *T2);
void isitici_suresi(const char **ad, const double *c, const double *m, const double *dT, const double *P);
void isil_denge(const char **ad, const double *c, const double *m1, const double *T1,
                const double *m2, const double *T2);

int main(void) {
    char muhendis[100];
    char sicil[50];
    int deney_sayisi = 0;

    printf("************************************************\n");
    printf("*   MALZEME LABORATUVARI ISIL DENEY SIMULASYONU  *\n");
    printf("************************************************\n");

    printf("Muhendis adi soyadi: ");
    if (fgets(muhendis, sizeof(muhendis), stdin) == NULL) return 0;
    *(muhendis + strcspn(muhendis, "\n")) = '\0';

    printf("Laboratuvar sicil no: ");
    if (fgets(sicil, sizeof(sicil), stdin) == NULL) return 0;
    *(sicil + strcspn(sicil, "\n")) = '\0';

    printf("\nHos geldiniz %s. Deneylere baslayabilirsiniz.\n", muhendis);

    while (1) {
        menuyu_goster();
        double girdi = sayi_al("Seciminiz (Cikis icin 0): ");
        int secim = (int)girdi;

        if (girdi != secim || secim < 0 || secim > 9) {
            printf("UYARI: Gecersiz secim! Lutfen 0-9 arasi bir deger girin.\n");
            continue;
        }

        if (secim == 0) {
            printf("\n========== OTURUM OZETI ==========\n");
            printf("Muhendis      : %s\n", muhendis);
            printf("Sicil No      : %s\n", sicil);
            printf("Yapilan deney : %d\n", deney_sayisi);
            printf("==================================\n");
            printf("Simulasyon sonlandirildi. Gorusmek uzere!\n");
            break;
        }

        // Deney degiskenleri
        double m, m1, m2, dT, Q, V, L0, A, d, T1, T2, P;

        printf("\n--- Deney %d icin degerleri giriniz ---\n", secim);
        switch (secim) {
            case 1:
                m  = pozitif_al("Kutle m (kg): ");
                dT = sayi_al("Sicaklik degisimi dT (C): ");
                break;
            case 2:
                Q = sayi_al("Verilen isi Q (J): ");
                m = sifirdan_farkli_al("Kutle m (kg): ");
                break;
            case 3:
            case 4:
                V = pozitif_al("Hacim V (m^3): ");
                break;
            case 5:
                L0 = pozitif_al("Ilk boy L0 (m): ");
                dT = sayi_al("Sicaklik degisimi dT (C): ");
                break;
            case 6:
                V  = pozitif_al("Ilk hacim V0 (m^3): ");
                dT = sayi_al("Sicaklik degisimi dT (C): ");
                break;
            case 7:
                A  = pozitif_al("Levha alani A (m^2): ");
                d  = sifirdan_farkli_al("Levha kalinligi d (m): ");
                T1 = sayi_al("Sicak taraf T1 (C): ");
                T2 = sayi_al("Soguk taraf T2 (C): ");
                break;
            case 8:
                m = pozitif_al("Kutle m (kg): ");
                do {
                    dT = sayi_al("Istenen sicaklik artisi dT (C): ");
                    if (dT < 0) printf("UYARI: Isitici sogutma yapamaz! dT negatif olamaz.\n");
                } while (dT < 0);
                P = sifirdan_farkli_al("Isitici gucu P (W): ");
                break;
            case 9:
                do {
                    m1 = pozitif_al("Malzeme kutlesi m1 (kg): ");
                    m2 = pozitif_al("Su kutlesi m2 (kg): ");
                    if (m1 == 0 && m2 == 0)
                        printf("UYARI: m1 ve m2 ayni anda sifir olamaz (payda sifir olur)!\n");
                } while (m1 == 0 && m2 == 0);
                T1 = sayi_al("Malzeme sicakligi T1 (C): ");
                T2 = sayi_al("Su sicakligi T2 (C): ");
                break;
        }

        // Deney tutanagi basligi
        printf("\n========== DENEY TUTANAGI ==========\n");
        printf("Muhendis  : %s\n", muhendis);
        printf("Sicil No  : %s\n", sicil);

        switch (secim) {
            case 1: isi_miktari(malzemeler, ozgul_isi, &m, &dT); break;
            case 2: sicaklik_degisimi(malzemeler, ozgul_isi, &Q, &m); break;
            case 3: kutle_olcum(malzemeler, ozkutle, &V); break;
            case 4: isi_sigasi(malzemeler, ozkutle, ozgul_isi, &V); break;
            case 5: boyca_uzama(malzemeler, uzama_kat, &L0, &dT); break;
            case 6: hacimce_genlesme(malzemeler, uzama_kat, &V, &dT); break;
            case 7: isi_iletimi(malzemeler, iletkenlik, &A, &d, &T1, &T2); break;
            case 8: isitici_suresi(malzemeler, ozgul_isi, &m, &dT, &P); break;
            case 9: isil_denge(malzemeler, ozgul_isi, &m1, &T1, &m2, &T2); break;
        }
        deney_sayisi++;
    }

    return 0;
}

void menuyu_goster(void) {
    printf("\n--- DENEY LISTESI ---\n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Cikis\n");
}

// Satiri okur, gecerli bir sayi girilene kadar tekrar ister
double sayi_al(const char *mesaj) {
    char satir[100];
    while (1) {
        printf("%s", mesaj);
        if (fgets(satir, sizeof(satir), stdin) == NULL) {
            printf("\nGiris sonlandi, program kapatiliyor.\n");
            exit(0);
        }
        char *son;
        double deger = strtod(satir, &son);
        while (isspace((unsigned char)*son)) son++;
        if (son != satir && *son == '\0') return deger;
        printf("UYARI: Lutfen gecerli bir sayi giriniz!\n");
    }
}

// Negatif olamayan degerler: negatifse ternary ile mutlak degeri alinir
double pozitif_al(const char *mesaj) {
    double deger = sayi_al(mesaj);
    printf("%s", (deger < 0) ? "UYARI: Negatif deger girildi, mutlak degeri alinacak.\n" : "");
    return (deger < 0) ? -deger : deger;
}

// Sifira bolmeye yol acacak degerler: sifir girilirse tekrar istenir
double sifirdan_farkli_al(const char *mesaj) {
    double deger;
    do {
        deger = pozitif_al(mesaj);
        if (deger == 0) printf("UYARI: Bu deger sifir olamaz (sifira bolme)! Tekrar giriniz.\n");
    } while (deger == 0);
    return deger;
}

double *sonuc_dizisi_ayir(void) {
    double *sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuc == NULL) printf("HATA: Bellek ayrilamadi!\n");
    return sonuc;
}

// Esitlikte indisi kucuk olan kalir (sadece kesin buyuk/kucukte degisir)
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) *maxIndis = i;
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) *minIndis = i;
    }
}

void enleri_yazdir(const char **ad, const double *sonuc, const char *birim) {
    int maxI, minI;
    enBuyukEnKucuk(sonuc, MALZEME_SAYISI, &maxI, &minI);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n", *(ad + maxI), *(sonuc + maxI), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(ad + minI), *(sonuc + minI), birim);
}

void sonuclari_yazdir(const char **ad, const double *sonuc, const char *etiket, const char *birim) {
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: %s = %12.2f %s\n", *(ad + i), etiket, *(sonuc + i), birim);
    }
    enleri_yazdir(ad, sonuc, birim);
}

// 1. Isi Miktari: Q = m * c * dT
void isi_miktari(const char **ad, const double *c, const double *m, const double *dT) {
    double *sonuc = sonuc_dizisi_ayir();
    if (sonuc == NULL) return;

    printf("Deney 1   : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", *m, *dT);
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = *m * *(c + i) * *dT;
    }
    sonuclari_yazdir(ad, sonuc, "Q", "J");

    if (*dT < 0)      printf("Yorum     : Q negatif, cisim isi verdi (sogudu).\n");
    else if (*dT > 0) printf("Yorum     : Q pozitif, cisim isi aldi (isindi).\n");
    else              printf("Yorum     : Sicaklik degismedi, isi alisverisi olmadi.\n");

    free(sonuc);
}

// 2. Sicaklik Degisimi: dT = Q / (m * c)
void sicaklik_degisimi(const char **ad, const double *c, const double *Q, const double *m) {
    double *sonuc = sonuc_dizisi_ayir();
    if (sonuc == NULL) return;

    printf("Deney 2   : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", *Q, *m);
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = *Q / (*m * *(c + i));
    }
    sonuclari_yazdir(ad, sonuc, "dT", "C");
    printf("Yorum     : Ozgul isisi kucuk olan malzemenin sicakligi daha cok degisir.\n");

    free(sonuc);
}

// 3. Kutle Olcum: m = rho * V
void kutle_olcum(const char **ad, const double *rho, const double *V) {
    double *sonuc = sonuc_dizisi_ayir();
    if (sonuc == NULL) return;

    printf("Deney 3   : Kutle Olcum (V = %.6f m^3)\n", *V);
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = *(rho + i) * *V;
    }
    sonuclari_yazdir(ad, sonuc, "m", "kg");
    printf("Yorum     : Ayni hacimde ozkutlesi buyuk olan malzeme daha agirdir.\n");

    free(sonuc);
}

// 4. Isi Sigasi: once m = rho * V, sonra C = m * c
void isi_sigasi(const char **ad, const double *rho, const double *c, const double *V) {
    double *sonuc = sonuc_dizisi_ayir();
    if (sonuc == NULL) return;

    printf("Deney 4   : Isi Sigasi (V = %.6f m^3)\n", *V);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = *(rho + i) * *V;
        *(sonuc + i) = kutle * *(c + i);
        printf("%-10s: m = %10.2f kg  ->  C = %12.2f J/K\n", *(ad + i), kutle, *(sonuc + i));
    }
    enleri_yazdir(ad, sonuc, "J/K");
    printf("Yorum     : Isi sigasi buyuk olan malzemeyi 1 K isitmak icin daha cok isi gerekir.\n");

    free(sonuc);
}

// 5. Boyca Uzama: dL = L0 * alfa * dT, L = L0 + dL
void boyca_uzama(const char **ad, const double *alfa, const double *L0, const double *dT) {
    double *sonuc = sonuc_dizisi_ayir();
    if (sonuc == NULL) return;

    printf("Deney 5   : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", *L0, *dT);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double dL = *L0 * *(alfa + i) * *dT;   // metre
        *(sonuc + i) = dL * 1000.0;              // diziye mm olarak yazilir
        printf("%-10s: dL = %8.2f mm   L = %.6f m\n", *(ad + i), *(sonuc + i), *L0 + dL);
    }
    enleri_yazdir(ad, sonuc, "mm");
    printf("Yorum     : Uzama katsayisi buyuk olan malzeme daha cok uzar (dT < 0 ise kisalir).\n");

    free(sonuc);
}

// 6. Hacimce Genlesme: dV = V0 * (3 * alfa) * dT
void hacimce_genlesme(const char **ad, const double *alfa, const double *V0, const double *dT) {
    double *sonuc = sonuc_dizisi_ayir();
    if (sonuc == NULL) return;

    printf("Deney 6   : Hacimce Genlesme (V0 = %.6f m^3, dT = %.2f C)\n", *V0, *dT);
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = *V0 * (3 * *(alfa + i)) * *dT * 1e6;   // m^3 -> cm^3
    }
    sonuclari_yazdir(ad, sonuc, "dV", "cm^3");
    printf("Yorum     : Hacimce genlesme katsayisi yaklasik 3 * alfa alinmistir.\n");

    free(sonuc);
}

// 7. Isi Iletimi: P = k * A * (T1 - T2) / d
void isi_iletimi(const char **ad, const double *k, const double *A, const double *d,
                 const double *T1, const double *T2) {
    double *sonuc = sonuc_dizisi_ayir();
    if (sonuc == NULL) return;

    printf("Deney 7   : Isi Iletimi (A = %.2f m^2, d = %.4f m, T1 = %.2f C, T2 = %.2f C)\n",
           *A, *d, *T1, *T2);
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = *(k + i) * *A * (*T1 - *T2) / *d;
    }
    sonuclari_yazdir(ad, sonuc, "P", "W");

    if (*T1 > *T2)      printf("Yorum     : Isi T1 tarafindan T2 tarafina akar. Iyi iletkenler daha cok isi gecirir.\n");
    else if (*T1 < *T2) printf("Yorum     : P negatif, isi T2 tarafindan T1 tarafina akar.\n");
    else                printf("Yorum     : Sicaklik farki yok, isi akisi olmaz.\n");

    free(sonuc);
}

// 8. Isitici Suresi: t = m * c * dT / P
void isitici_suresi(const char **ad, const double *c, const double *m, const double *dT, const double *P) {
    double *sonuc = sonuc_dizisi_ayir();
    if (sonuc == NULL) return;

    printf("Deney 8   : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", *m, *dT, *P);
    printf("------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = *m * *(c + i) * *dT / *P;
        long toplam_sn = (long)(*(sonuc + i) + 0.5);
        printf("%-10s: t = %12.2f s  (%ld dk : %02ld sn)\n",
               *(ad + i), *(sonuc + i), toplam_sn / 60, toplam_sn % 60);
    }
    enleri_yazdir(ad, sonuc, "s");
    printf("Yorum     : Ozgul isisi buyuk olan malzemeyi isitmak daha uzun surer.\n");

    free(sonuc);
}

// 9. Isil Denge: T_son = (m1*c*T1 + m2*c_su*T2) / (m1*c + m2*c_su)
void isil_denge(const char **ad, const double *c, const double *m1, const double *T1,
                const double *m2, const double *T2) {
    double *sonuc = sonuc_dizisi_ayir();
    if (sonuc == NULL) return;

    printf("Deney 9   : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg su, T2 = %.2f C)\n",
           *m1, *T1, *m2, *T2);
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*m1 * *(c + i) * *T1 + *m2 * C_SU * *T2) / (*m1 * *(c + i) + *m2 * C_SU);
    }
    sonuclari_yazdir(ad, sonuc, "T_son", "C");

    if (*T1 > *T2)      printf("Yorum     : Malzeme isi verdi, su isi aldi.\n");
    else if (*T1 < *T2) printf("Yorum     : Malzeme isi aldi, su isi verdi.\n");
    else                printf("Yorum     : Isi alisverisi olmadi.\n");

    free(sonuc);
}
