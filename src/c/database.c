#include <stdio.h>
#include <string.h>
#include "../header/database.h"

void setupDummyWebsites(WebDatabase *W) {
    W->nEff = 0; 
    WebPage web[] = {
        {1, "mysteryshack.com", "Tempat paling ajaib di Nangor Falls (dan satu-satunya yang punya diskon 0%!). \nLihatlah Jackalope asli! Lihatlah batu yang menyerupai wajah Stun! \nPeringatan: Barang yang sudah dibeli tidak dapat dikembalikan, apalagi kalau Anda baru sadar itu cuma barang rongsokan yang ditempel lem."},
        {2, "gideon-tent.org", "BACA MASA DEPANMU DI SINI!\nLil' Gideon tahu segalanya tentangmu."},
        {3, "journal-3.nf", "Properti milik Dipper Pinus. Jangan dibaca kecuali kamu siap menghadapi anomali."},
        {4, "batu-ajaib-asli.com", "BATU AJAIB ASLI LANGSUNG DARI GUA MISTERIUS!\nDijamin 100% batu asli."},
        {5, "topi-pinus-original.com", "TOPI PINUS IKONIK ORIGINAL!\nStok terbatas, dapatkan sekarang!"},
        {6, "mystery-journals.net", "Kumpulan teori konspirasi mengenai kota Nangor Falls."},
        {7, "cipher-codes.itb", "Pesan rahasia: 'Buy Gold, Bye!'. Hati-hati dengan segitiga kuning."},
        {8, "ethiopian-people.negus.com", "Negus adalah gelar kerajaan yang berasal dari bahasa Ge'ez/Semit Kuno (di Etiopia) yang berarti raja atau pemimpin."},
        {10, "genshinimpact.com", "Region Snezhnaya di Genshin Impact dijadwalkan resmi rilis pada 12 Agustus 2026. \nSebagai wilayah Cryo yang dipimpin oleh Tsaritsa dan markas Fatui, rilis ini akan menjadi salah satu update terbesar dalam sejarah game tersebut."},
        {11, "nupid-stigger.com", "Seorang mentee mengirimkan stiker yang lucu di grup Klan A."},
        {12, "dedrickconway.medium.com", "Kata \"nigga\" berasal dari kata \"Negus\". \nNegus adalah gelar kerajaan untuk raja-raja Ethiopia dan Afrika. \nSeperti yang kita semua tahu, begitu kita diperbudak, Negus berubah menjadi \"Niggers\". Perubahan huruf \"e\" menjadi \"I\" melambangkan pemenggalan kepala orang kulit hitam karena secara teknis, begitu seseorang diperbudak, ia dianggap mati."},
        {13, "all-about-me.com", "Tugas dari Pak Armein"}
    };

    int totalWeb = sizeof(web) / sizeof(web[0]);

    for (int i = 0; i < totalWeb; i++) {
        if (i < MAX_WEB_PAGES) {
            W->data[i].id = web[i].id;
            strcpy(W->data[i].url, web[i].url);
            strcpy(W->data[i].content, web[i].content);
            W->nEff++; 
        }
    }
}