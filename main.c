#include <stdio.h>

int no;
float ortalama;
char isim[40];
struct ogrenci {
    int no;
    float ortalama;
    char isim[40];
};
void ogrenciEkle(){
FILE* fptr;
fptr = fopen("ogrenci.dat","a");
if(fptr == NULL) {
    printf("Dosya basarisiz\n ");
}
else {
    printf("Ogrenci bilgilerini giriniz;\n Numara:\t Ortalama:\t Isim:\t");
    scanf("%d %f %s",&no,&ortalama,isim);
    fprintf(fptr,"%d %f %s\n",no,ortalama,isim);
}
fclose(fptr);
}
void listele(){
FILE* fptr;
fptr = fopen("ogrenci.dat","r");
if(fptr == NULL) {
    printf("Dosya basarisiz\n ");
}
else {
   while (fscanf(fptr,"%d %f %s",&no,&ortalama,isim)==3){
    printf(" %d %f %s\n",no,ortalama,isim);
}
}
fclose(fptr);
}
void ara() {
    FILE* fptr;
    int arananNO;
    int bulundu=0;
    fptr = fopen("ogrenci.dat","r");
    if(fptr == NULL)
        printf("Dosya basarisiz\n ");
        else{
        printf("Aranan mevcut numarayi giriniz: ");
            scanf("%d",&arananNO);
       while ( fscanf(fptr,"%d %f %s",&no,&ortalama,isim)==3)
{
            if (no==arananNO) {
                printf("No:%d Ortalama:%.2f Isim:%s\n",no,ortalama,isim);
    bulundu=1;
                printf("Ogrenci bulundu\n");
    break;
}
}
         if (bulundu==0) {
             printf("Ogrenci bulunamadi\n ");
         }
        }
    fclose(fptr);
    }
void sil() {
    FILE* fptr;
    FILE* gecici;
    int silinecekNo;
    int bulundu=0; //öğrenci bulunamadı anlamında kullanıldı
    fptr = fopen("ogrenci.dat","r");
    gecici=fopen("gecici.dat ","w");
    if(fptr == NULL || gecici==NULL) {
        printf("Dosya acilamadi\n ");
        if (fptr!=NULL) //iki dosya var bu yüzden ayrıca yaptık ki biri açıldıysa kapansın diye
            fclose(fptr);
            if (gecici!=NULL)
                fclose(gecici);
                return;
            }
            printf("Silinecek mevcut numarayi giriniz: ");
            scanf("%d",&silinecekNo);
            while (fscanf(fptr,"%d %f %s",&no,&ortalama,isim)==3) {
                if (no==silinecekNo) {
                    bulundu=1;
                }
                else {
                    fprintf(gecici,"%d %f %s\n",no,ortalama,isim);
                }
            }
            fclose(fptr);
            fclose(gecici);
            remove("ogrenci.dat");
            rename("gecici.dat","ogrenci.dat");
            if (bulundu==1)
                printf("Ogrenci silindi\n");
            else
                printf("Ogrenci bulunamadı\n");
}
void cikis() {
    printf("Programdan cikis yapildi.\n");
}
int main() {
    int sec;
    do{
    printf("\n-----------------------------------\n");
    printf("-------OGRNECİ KAYİT SİSTEMİ-------\n") ;
    printf("-----------------------------------\n");
    printf("1-Ogrenci ekle\n");
    printf("2-Listele\n");
    printf("3-Ara\n");
    printf("4-Sil\n");
    printf("5-Cikis\n");
        printf("Seciminizi giriniz: ");
        scanf("%d",&sec);
    switch (sec) {
        case 1:
ogrenciEkle();
            break;
            case 2:
            listele();
            break;
            case 3:
            ara();
            break;
            case 4:
            sil();
            break;
            case 5:
            cikis();
            break;
    }
    }while (sec != 5);
        return 0;

}