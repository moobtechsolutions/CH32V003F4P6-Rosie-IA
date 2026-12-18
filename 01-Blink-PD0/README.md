# 01 — Blink no PD0

Primeiro teste na placa CH32V003F4P6-EVT-R0: pisca o LED1 a cada 500 ms.

## Ligações

![Ligações do kit CH32V003F4P6 com NRST](../ligacoes-kit-ch32v003f4p6-nrst.svg)

- Jumper do **PD0** para o **LED1** no header de LEDs da placa
- WCH-LinkE: **SWIO/TMS → PD1**, **GND → GND**, **3V3 → 3V**
- Recomendado: **RST → PD7/NRST** (recuperação se o firmware travar o chip; PD7 fica como NRST, não usar como GPIO)
- Opcional, só para serial/`printf`: **RX → PD5** e **TX → PD6**
- Não ligar o USB da placa junto: ela é alimentada pelo WCH-LinkE (3V3)
- No MounRiver Studio, gravador selecionado como **WCH-LinkRV**

## Uso

Crie um projeto para o CH32V003F4P6 no MounRiver Studio e substitua o `User/main.c` pelo `main.c` desta pasta.
