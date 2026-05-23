#include <stdio.h>
#include <string.h>

#include "../header/database.h"

void setupDummyWebsites(WebDatabase *W) {
    W->nEff = 0; 
    WebPage web[] = {
        {1, "mysteryshack.com", "Tempat paling ajaib di Nangor Falls (dan satu-satunya yang punya diskon 0%!). \nLihatlah Jackalope asli! Lihatlah batu yang menyerupai wajah Stun! \nPeringatan: Barang yang sudah dibeli tidak dapat dikembalikan, \napalagi kalau Anda baru sadar itu cuma barang rongsokan yang ditempel lem."},
        {2, "gideon-tent.org", "BACA MASA DEPANMU DI SINI!\nLil' Gideon tahu segalanya tentangmu."},
        {3, "journal.3.com", "Properti milik Dipper Pinus. Jangan dibaca kecuali kamu siap menghadapi anomali."},
        {4, "batu-ajaib-asli.com", "BATU AJAIB ASLI LANGSUNG DARI GUA MISTERIUS!\nDijamin 100% batu asli."},
        {5, "topi-pinus-original.com", "TOPI PINUS IKONIK ORIGINAL!\nStok terbatas, dapatkan sekarang!"},
        {6, "mystery-journals.net", "Kumpulan teori konspirasi mengenai kota Nangor Falls."},
        {7, "cipher-codes.itb", "Pesan rahasia: 'Buy Gold, Bye!'. Hati-hati dengan segitiga kuning."},
        {8, "genshinimpact.com", "Region Snezhnaya di Genshin Impact dijadwalkan resmi rilis pada 12 Agustus 2026. \nSebagai wilayah Cryo yang dipimpin oleh Tsaritsa dan markas Fatui, rilis ini akan menjadi salah satu update terbesar dalam sejarah game tersebut."},
        {9, "all-about-me.com", "Tugas dari Pak Armein. \nPerkenalkan diri Anda"},
        {10, "anonymous1.com", "Also I don't know if anyone need to hear this, \nbut you only had yourself in this world, be kind to yourself, and just laugh at everything. \nPeople will eventually forget each other anyways."},
        {11, "anonymous2.com", "All of the sudden, I cried. \nAll those attempts of trying to die made me realize how dumb I am. \nI just cried in front of my mom because what if the world suddenly stopped, \nI won't be able to enjoy the small moments that I had never appreciated, where would I even go after I die. \nI would miss her nags, I would wish my brother's chaotic act. \nAll of that could have been stopped if I were closer to the road during on of my walks. \nI don't know why I did that. \nI can't believe I cried for such a childish reason. \nMaybe I do have a will to live after all."},
        {12, "storming.ake", "inget ini udah last milestone nextnya sisa pitch deck doang, nanti kita bakal presentasi gue harap kita ga musuhan dan keliatan ga akur timnya."},
        {13, "six.itb.ac.id", "Situs web resmi milik Institut Teknologi Bandung."},
        {14, "youtube.com", "Platform berbagi video terbesar di dunia, \ntempat Anda dapat menemukan berbagai jenis konten, \nmulai dari vlog, tutorial, musik, hingga hiburan."},
        {15, "google.com", "Mesin pencari terbesar di dunia, \ntempat Anda dapat menemukan informasi tentang apa saja, \ndari berita terbaru hingga resep masakan."},
        {16, "facebook.com", "Platform media sosial yang memungkinkan Anda terhubung dengan teman dan keluarga, \nmembagikan foto, video, dan pembaruan kehidupan."},
        {17, "twitter.com", "Platform media sosial yang memungkinkan Anda berbagi pemikiran dan berita dalam bentuk tweet singkat."},
        {18, "instagram.com", "Platform berbagi foto dan video yang memungkinkan Anda mengikuti teman, selebriti, dan merek favorit Anda."},
        {19, "linkedin.com", "Platform profesional yang memungkinkan Anda membangun jaringan bisnis dan mencari peluang karir."},
        {20, "wikipedia.org", "Ensiklopedia online yang menyediakan informasi tentang berbagai topik yang ditulis oleh sukarelawan di seluruh dunia."}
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

boolean isValidURL(char *url) {
    if (!url || !*url) return false;

    char *urlCursor = url;
    while (*urlCursor && *urlCursor != '.') {
        char ch = *urlCursor;
        if (!((ch>='a' && ch<='z') || (ch>='A' && ch<='Z') || (ch>='0' && ch<='9') || ch=='-')) return false;
        urlCursor++;
    }

    int domainLen = urlCursor - url;
    if (domainLen < 1 || domainLen > 63 || url[0] == '-' || urlCursor[-1] == '-') return false;
    if (*urlCursor != '.') return false;

    while (*urlCursor == '.') {
        char *extStart = ++urlCursor;
        while (*urlCursor && *urlCursor != '.') {
            char ch = *urlCursor;
            if (!((ch>='a' && ch<='z') || (ch>='A' && ch<='Z'))) return false;
            urlCursor++;
        }
        if (urlCursor - extStart < 2) return false;
    }

    return *urlCursor == '\0';
}