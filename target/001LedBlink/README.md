# 001 - LED Yakma (Register Seviyesi)

Nucleo-F401RE kartındaki LD2 LED'ini (PA5) HAL kütüphanesi kullanmadan,
doğrudan register'lara yazarak yakan ilk projem.

## Donanım

- Nucleo-F401RE
- Dahili LED: LD2 → PA5

## Nasıl çalışıyor?

LED'i yakmak için 3 register'a birer bit yazıyorum:

| Adım                    | Register    | Adres      | İşlem           |
| ----------------------- | ----------- | ---------- | --------------- |
| 1. GPIOA'nın saatini aç | RCC_AHB1ENR | 0x40023830 | `\|= (1 << 0)`  |
| 2. PA5'i çıkış yap      | GPIOA_MODER | 0x40020000 | `\|= (1 << 10)` |
| 3. LED'i yak            | GPIOA_ODR   | 0x40020014 | `\|= (1 << 5)`  |

Son olarak program `while (1);` ile sonsuz döngüde bekler. Register'lar
son yazılan değeri koruduğu için LED sürekli yanık kalır.

## Kod

```c
uint32_t *pClkCtrlReg   = (uint32_t*)0x40023830; // RCC_AHB1ENR
uint32_t *pPortAModeReg = (uint32_t*)0x40020000; // GPIOA_MODER
uint32_t *pPortAOutReg  = (uint32_t*)0x40020014; // GPIOA_ODR

*pClkCtrlReg   |= (1 << 0);   // GPIOA'nın saatini aç
*pPortAModeReg |= (1 << 10);  // PA5'i çıkış yap
*pPortAOutReg  |= (1 << 5);   // LED'i yak

while (1);
```

## Öğrendiklerim

- Pointer'lar ile belirli bir bellek adresine (register'a) erişmek
- `|=` ile register'daki diğer bitlere dokunmadan tek bir biti açmak
- `1 << n` ile n numaralı biti seçmek
- Bir çevre birimini kullanmadan önce saatini açmak gerektiği
- MODER'de her pin 2 bit, ODR'de 1 bit kullanır
- Register'lar memory-mapped I/O'dur: bir adrese yazmak doğrudan donanımı değiştirir
- Gömülü programlarda `main` bitmemeli, bu yüzden sonsuz döngü kullanılır

## Araçlar

STM32CubeIDE · macOS
