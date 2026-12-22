#include <iostream>
#include <string>
#include <fstream>
#include <limits>
using namespace std;

struct Ayakkabi
{
    int kod;
    string marka;
    string model;
    int numara;
    string renk;
    double fiyat;
    int stok;
};

Ayakkabi ayakkabilar[100];
int adet = 0;
double ciro = 0;

// Sayisal veri girisi
int sayiOku()
{
    int sayi;
    while (!(cin >> sayi))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gecerli bir sayi giriniz: ";
    }
    return sayi;
}

// Fiyat girisi
double fiyatOku()
{
    double fiyat;
    while (!(cin >> fiyat) || fiyat < 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gecerli bir fiyat giriniz: ";
    }
    return fiyat;
}

// Dosyaya kaydetme
void dosyayaKaydet()
{
    ofstream dosya("ayakkabilar.txt");

    if (!dosya)
    {
        cout << "Dosya kaydedilemedi!" << endl;
        return;
    }

    dosya << adet << endl;
    dosya << ciro << endl;

    for (int i = 0; i < adet; i++)
    {
        dosya << ayakkabilar[i].kod << endl;
        dosya << ayakkabilar[i].marka << endl;
        dosya << ayakkabilar[i].model << endl;
        dosya << ayakkabilar[i].numara << endl;
        dosya << ayakkabilar[i].renk << endl;
        dosya << ayakkabilar[i].fiyat << endl;
        dosya << ayakkabilar[i].stok << endl;
    }

    dosya.close();
}

// Dosyadan bilgileri okuma
void dosyadanOku()
{
    ifstream dosya("ayakkabilar.txt");

    if (dosya.is_open())
    {
        if (!(dosya >> adet >> ciro) || adet < 0 || adet > 100)
        {
            adet = 0;
            ciro = 0;
            return;
        }

        for (int i = 0; i < adet; i++)
        {
            dosya >> ayakkabilar[i].kod;
            dosya >> ws;
            getline(dosya, ayakkabilar[i].marka);
            getline(dosya, ayakkabilar[i].model);
            dosya >> ayakkabilar[i].numara;
            dosya >> ws;
            getline(dosya, ayakkabilar[i].renk);
            dosya >> ayakkabilar[i].fiyat;
            dosya >> ayakkabilar[i].stok;

            if (!dosya)
            {
                adet = i;
                break;
            }
        }

        dosya.close();
    }
}

// Urun koduna gore ayakkabi bulma
int ayakkabiBul(int kod)
{
    for (int i = 0; i < adet; i++)
    {
        if (ayakkabilar[i].kod == kod)
        {
            return i;
        }
    }

    return -1;
}

// Ayakkabi bilgilerini yazdirma
void bilgiGoster(int i)
{
    cout << "\n-----------------------------" << endl;
    cout << "Urun kodu: " << ayakkabilar[i].kod << endl;
    cout << "Marka: " << ayakkabilar[i].marka << endl;
    cout << "Model: " << ayakkabilar[i].model << endl;
    cout << "Numara: " << ayakkabilar[i].numara << endl;
    cout << "Renk: " << ayakkabilar[i].renk << endl;
    cout << "Fiyat: " << ayakkabilar[i].fiyat << " TL" << endl;
    cout << "Stok: " << ayakkabilar[i].stok << endl;
    cout << "-----------------------------" << endl;
}

// Ayakkabi bilgilerini girme
void bilgiGir(int i)
{
    cout << "Marka: ";
    cin >> ws;
    getline(cin, ayakkabilar[i].marka);

    cout << "Model: ";
    getline(cin, ayakkabilar[i].model);

    cout << "Numara: ";
    ayakkabilar[i].numara = sayiOku();

    cout << "Renk: ";
    cin >> ws;
    getline(cin, ayakkabilar[i].renk);

    cout << "Fiyat: ";
    ayakkabilar[i].fiyat = fiyatOku();

    do
    {
        cout << "Stok adedi: ";
        ayakkabilar[i].stok = sayiOku();

        if (ayakkabilar[i].stok < 0)
            cout << "Stok negatif olamaz!" << endl;

    } while (ayakkabilar[i].stok < 0);
}

// Ayakkabi ekleme
void ayakkabiEkle()
{
    if (adet >= 100)
    {
        cout << "Depo dolu!" << endl;
        return;
    }

    int kod;

    cout << "\n===== AYAKKABI EKLEME =====" << endl;
    cout << "Urun kodu: ";
    kod = sayiOku();

    if (ayakkabiBul(kod) != -1)
    {
        cout << "Bu urun kodu zaten kullaniliyor!" << endl;
        return;
    }

    ayakkabilar[adet].kod = kod;

    bilgiGir(adet);

    adet++;

    dosyayaKaydet();

    cout << "Ayakkabi basariyla eklendi!" << endl;
}

// Ayakkabilari listeleme
void ayakkabiListele()
{
    cout << "\n===== AYAKKABI LISTESI =====" << endl;

    if (adet == 0)
    {
        cout << "Kayitli ayakkabi bulunamadi!" << endl;
        return;
    }

    for (int i = 0; i < adet; i++)
    {
        bilgiGoster(i);
    }
}

// Ayakkabi arama
void ayakkabiAra()
{
    int kod;

    cout << "\n===== AYAKKABI ARAMA =====" << endl;
    cout << "Aranacak urun kodu: ";
    kod = sayiOku();

    int index = ayakkabiBul(kod);

    if (index == -1)
    {
        cout << "Ayakkabi bulunamadi!" << endl;
    }
    else
    {
        bilgiGoster(index);
    }
}

// Ayakkabi guncelleme
void ayakkabiGuncelle()
{
    int kod;

    cout << "\n===== AYAKKABI GUNCELLEME =====" << endl;
    cout << "Guncellenecek urun kodu: ";
    kod = sayiOku();

    int index = ayakkabiBul(kod);

    if (index == -1)
    {
        cout << "Ayakkabi bulunamadi!" << endl;
        return;
    }

    cout << "Yeni bilgileri giriniz." << endl;

    bilgiGir(index);

    dosyayaKaydet();

    cout << "Ayakkabi basariyla guncellendi!" << endl;
}

// Ayakkabi silme
void ayakkabiSil()
{
    int kod;

    cout << "\n===== AYAKKABI SILME =====" << endl;
    cout << "Silinecek urun kodu: ";
    kod = sayiOku();

    int index = ayakkabiBul(kod);

    if (index == -1)
    {
        cout << "Ayakkabi bulunamadi!" << endl;
        return;
    }

    for (int i = index; i < adet - 1; i++)
    {
        ayakkabilar[i] = ayakkabilar[i + 1];
    }

    adet--;

    dosyayaKaydet();

    cout << "Ayakkabi basariyla silindi!" << endl;
}

// Ayakkabi satisi
void ayakkabiSatis()
{
    int kod, miktar;

    cout << "\n===== AYAKKABI SATISI =====" << endl;
    cout << "Satilacak urun kodu: ";
    kod = sayiOku();

    int index = ayakkabiBul(kod);

    if (index == -1)
    {
        cout << "Ayakkabi bulunamadi!" << endl;
        return;
    }

    cout << "Mevcut stok: " << ayakkabilar[index].stok << endl;
    cout << "Satis miktari: ";
    miktar = sayiOku();

    if (miktar <= 0)
    {
        cout << "Gecersiz miktar!" << endl;
        return;
    }

    if (miktar > ayakkabilar[index].stok)
    {
        cout << "Yetersiz stok!" << endl;
        return;
    }

    double tutar = miktar * ayakkabilar[index].fiyat;

    ayakkabilar[index].stok -= miktar;
    ciro += tutar;

    dosyayaKaydet();

    cout << "Satis basariyla tamamlandi!" << endl;
    cout << "Toplam tutar: " << tutar << " TL" << endl;
    cout << "Kalan stok: " << ayakkabilar[index].stok << endl;
}

// Stok durumu
void stokDurumu()
{
    int toplamStok = 0;

    cout << "\n===== STOK DURUMU =====" << endl;

    for (int i = 0; i < adet; i++)
    {
        cout << ayakkabilar[i].marka << " "
             << ayakkabilar[i].model
             << " | Stok: " << ayakkabilar[i].stok;

        if (ayakkabilar[i].stok == 0)
        {
            cout << " - STOK TUKENDI!";
        }
        else if (ayakkabilar[i].stok <= 5)
        {
            cout << " - AZ STOK!";
        }

        cout << endl;

        toplamStok += ayakkabilar[i].stok;
    }

    cout << "\nUrun cesidi: " << adet << endl;
    cout << "Toplam stok: " << toplamStok << endl;
}

// Toplam ciro
void ciroGoster()
{
    cout << "\n===== TOPLAM CIRO =====" << endl;
    cout << "Toplam satis geliri: " << ciro << " TL" << endl;
}

// Ana program
int main()
{
    dosyadanOku();

    int secim;

    do
    {
        cout << "\n================================" << endl;
        cout << "      AYAKKABICI OTOMASYONU" << endl;
        cout << "================================" << endl;
        cout << "1- Ayakkabi Ekle" << endl;
        cout << "2- Ayakkabilari Listele" << endl;
        cout << "3- Ayakkabi Ara" << endl;
        cout << "4- Ayakkabi Guncelle" << endl;
        cout << "5- Ayakkabi Sil" << endl;
        cout << "6- Ayakkabi Satisi Yap" << endl;
        cout << "7- Stok Durumu" << endl;
        cout << "8- Toplam Ciro" << endl;
        cout << "0- Cikis" << endl;
        cout << "================================" << endl;
        cout << "Seciminiz: ";

        secim = sayiOku();

        switch (secim)
        {
            case 1:
                ayakkabiEkle();
                break;

            case 2:
                ayakkabiListele();
                break;

            case 3:
                ayakkabiAra();
                break;

            case 4:
                ayakkabiGuncelle();
                break;

            case 5:
                ayakkabiSil();
                break;

            case 6:
                ayakkabiSatis();
                break;

            case 7:
                stokDurumu();
                break;

            case 8:
                ciroGoster();
                break;

            case 0:
                dosyayaKaydet();
                cout << "Program kapatiliyor..." << endl;
                break;

            default:
                cout << "Hatali secim!" << endl;
        }

    } while (secim != 0);

    return 0;
}
