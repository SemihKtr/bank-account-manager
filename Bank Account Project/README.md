# Bank Account Management System

CENG 140 (C Programming) dersi sonrası, struct kullanımı, dosya I/O,
dinamik bellek yönetimi (malloc/realloc/free) ve modüler C proje
yapısını pekiştirmek için yazılmış bir pratik projesi.

## Özellikler

- Hesap listeleme
- Para yatırma / çekme
- Hesaplar arası transfer (başarısız transferde otomatik geri ödeme)
- Hesap ekleme / silme (dinamik bellek ile)
- En zengin / en fakir hesabı bulma
- Hesap numarasına göre arama
- İsme göre arama
- Toplam bakiye hesaplama
- Program kapanışında bakiyeye göre otomatik sıralama ve dosyaya kaydetme
- Hatalı kullanıcı girdisine karşı koruma (scanf doğrulama, stdin temizleme)

## Proje yapısı

- `bank_account.h` — struct tanımı ve fonksiyon prototipleri
- `functions.c` — tüm iş mantığı
- `main.c` — menü döngüsü ve kullanıcı etkileşimi
- `accounts.txt` — hesap verilerinin tutulduğu dosya

## Nasıl çalıştırılır

```bash
gcc -Wall -ansi -pedantic-errors *.c -o bank_account
./bank_account
```

## Öğrenilenler

- Pointer'a pointer (`ACCOUNT**`) kullanarak fonksiyonlar arası
  dinamik dizi güncelleme
- `realloc` ile dizi boyutunu çalışma zamanında değiştirme
- Dosyadan okuma/yazma (`fscanf`/`fprintf`)
- Girdi doğrulama ve `stdin` temizleme (hatalı `scanf` girdisi sonrası)
- Fonksiyonları "çekirdek mantık" (core) ve "kullanıcı arayüzü"
  (menü) katmanlarına ayırma

## Notlar

Bu proje bir portföy ürünü değil, kişisel bir alıştırma ve öğrenme
sürecinin kaydıdır. Commit geçmişi projenin zaman içinde nasıl
geliştiğini gösterir.
