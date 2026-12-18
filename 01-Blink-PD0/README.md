# 01 — Blink no PD0

Primeiro teste na placa CH32V003F4P6-EVT-R0: pisca o LED1 a cada 500 ms.

## Ligações

- Jumper do **PD0** para o **LED1** no header de LEDs da placa
- WCH-LinkE: **SWIO/TMS → PD1**, **GND → GND**, **3V3 → 3V**
- No MounRiver Studio, gravador selecionado como **WCH-LinkRV**

## Uso

Crie um projeto para o CH32V003F4P6 no MounRiver Studio e substitua o `User/main.c` pelo `main.c` desta pasta.
