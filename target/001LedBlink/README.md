# 001 - LED Blink (Register Seviyesi)

Nucleo-F401RE kartındaki LD2 LED'ini (PA5) HAL kütüphanesi kullanmadan,
doğrudan register'lara yazarak yakıp söndüren ilk projem.

## Donanım

- Nucleo-F401RE
- Dahili LED: LD2 → PA5

## Nasıl çalışıyor?

LED'i yakmak için 3 register'a birer bit yazıyorum:

| Adım                    | Register    | Adres      | İşlem           |
| ----------------------- | ----------- | ---------- | --------------- |
| 1. GPIOA'nın saatini aç | RCC_AHB1ENR | 0x40023830 | `\|= (1 << 0)`  |
| 2. PA5'i çıkış yap      | GPIOA_MODER | 0x40020000 | `\|= (1 << 10)` |
| 3. LED'i yak / söndür   | GPIOA_ODR   | 0x40020014 | `^= (1 << 5)`   |

## Öğrendiklerim

- Pointer'lar ile belirli bir bellek adresine (register'a) erişmek
- Bitwise operatörler: `|=` biti açar, `&= ~` kapatır, `^=` tersine çevirir
- `1 << n` ile n numaralı biti seçmek
- Bir çevre birimini kullanmadan önce saatini açmak gerektiği
- MODER'de her pin 2 bit, ODR'de 1 bit kullanır
- Register'lar memory-mapped I/O'dur: bir adrese yazmak doğrudan donanımı değiştirir

## Araçlar

STM32CubeIDE · macOS
