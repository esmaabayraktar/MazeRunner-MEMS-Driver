# MazeRunner_L476RG - MEMS Sürücü Modülü (X-NUCLEO-IKS01A3 / LSM6DSO)

Bu paket, ana projedeki `app_main.h` (`GameContext_t`) yapısıyla birebir uyumlu olacak şekilde hazırlanmıştır.

## Kurulum ve Entegrasyon Adımları

1. **Dosyaları Projeye Kopyalayın:**
   - `Core/Inc/mems.h` -> Projedeki `Core/Inc/` klasörüne
   - `Core/Src/mems.c` -> Projedeki `Core/Src/` klasörüne

2. **`app_main.c` İçine Ekleyin:**
   - Dosya başına:
     ```c
     #include "mems.h"
     ```
   - `App_Init()` fonksiyonu içine:
     ```c
     if (MEMS_Init(&hi2c1)) {
         MEMS_Calibrate();
     }
     ```
   - `App_Loop()` fonksiyonu içindeki `50 Hz` (`tick_50hz_flag`) bloğunun en başına (fizik ve ekran güncellemesinden önce):
     ```c
     MEMS_Update(&gameCtx);
     ```

3. **Donanım Pin Notu:**
   - `X-NUCLEO-IKS01A3` genişletme kartı Arduino `D15 (SCL)` / `D14 (SDA)` hatlarını kullanır; `NUCLEO-L476RG` üzerinde bunlar **`PB8 (I2C1_SCL)`** ve **`PB9 (I2C1_SDA)`** pinleridir.
