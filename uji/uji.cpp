#include "perintah.h"
#include <cstdio>
int gagal=0;
void cek(const char*s,Aksi a,int m){Perintah p=periksa(s);bool ok=p.aksi==a&&p.menit==m;gagal+=!ok;printf("%s %s\n",ok?"lolos":"GAGAL",s);}
int main(){
 cek("{\"kipas\":\"nyala\",\"menit\":60}",NYALA,60); cek("{\"kipas\":\"mati\"}",MATI,0);
 cek("{\"kipas\":\"tolak\"}",TOLAK,0); cek("{\"kipas\":\"nyala\"}",TOLAK,0);
 cek("{\"kipas\":\"nyala\",\"menit\":480}",NYALA,480); cek("{\"kipas\":\"nyala\",\"menit\":481}",TOLAK,0);
 cek("{\"kipas\":\"nyala\",\"menit\":99999}",TOLAK,0); cek("{\"kipas\":\"nyala\",\"menit\":-5}",TOLAK,0);
 cek("{\"kipas\":\"nyala\",\"menit\":\"60\"}",TOLAK,0); cek("{\"kompor\":\"nyala\",\"menit\":60}",TOLAK,0);
 cek("Baik, kipas saya nyalakan",TOLAK,0); cek("",TOLAK,0);
 printf("gagal=%d\n",gagal);return gagal;}
