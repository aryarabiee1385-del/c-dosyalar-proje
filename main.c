#include <stdio.h>
#include <string.h>

#define MAX_OYUNCU 20

struct oyuncular {
    char ad[50];
    char soyad[50];
    int mac_sayisi;
    int hatali_pas;
    int isabetli_pas;
};

void ekle(struct oyuncular dizi[], int *sayi, const char ad[], const char soyad[], int hatali, int isabetli) {
    int i;
    for (i = 0; i < *sayi; i++) {
        if (strcmp(dizi[i].ad, ad) == 0 && strcmp(dizi[i].soyad, soyad) == 0) {
            dizi[i].mac_sayisi += 1;
            dizi[i].hatali_pas += hatali;
            dizi[i].isabetli_pas += isabetli;
            return;
        }
    }

    if (*sayi < MAX_OYUNCU) {
        strcpy(dizi[*sayi].ad, ad);
        strcpy(dizi[*sayi].soyad, soyad);
        dizi[*sayi].mac_sayisi = 1;
        dizi[*sayi].hatali_pas = hatali;
        dizi[*sayi].isabetli_pas = isabetli;
        (*sayi)++;
    } else {
        printf("Uyari: Maksimum 20 oyuncu sinirina ulasildi, %s %s eklenemedi.\n", ad, soyad);
    }
}

void yazdir(struct oyuncular dizi[], int sayi) {
    FILE *fp = fopen("toplam.txt", "w");
    int i;

    if (fp == NULL) {
        printf("toplam.txt acilamadi.\n");
        return;
    }

    for (i = 0; i < sayi; i++) {
        if (fprintf(fp, "%s %s %d %d %d\n",
                    dizi[i].ad,
                    dizi[i].soyad,
                    dizi[i].mac_sayisi,
                    dizi[i].hatali_pas,
                    dizi[i].isabetli_pas) < 0) {
            printf("toplam.txt yazma hatasi.\n");
            fclose(fp);
            return;
        }
        printf("%s %s %d %d %d\n",
               dizi[i].ad,
               dizi[i].soyad,
               dizi[i].mac_sayisi,
               dizi[i].hatali_pas,
               dizi[i].isabetli_pas);
    }

    fclose(fp);
    printf("toplam.txt basariyla olusturuldu.\n");
}

int main(void) {
    FILE *fp = fopen("paslar.txt", "r");
    struct oyuncular takim[MAX_OYUNCU];
    int oyuncu_sayisi = 0;
    char ad[50];
    char soyad[50];
    int hatali;
    int isabetli;

    if (fp == NULL) {
        printf("paslar.txt acilamadi.\n");
        return 1;
    }

    while (fscanf(fp, "%49s %49s %d %d", ad, soyad, &hatali, &isabetli) == 4) {
        ekle(takim, &oyuncu_sayisi, ad, soyad, hatali, isabetli);
    }

    fclose(fp);
    yazdir(takim, oyuncu_sayisi);

    return 0;
}
