# 03 — Dois LEDs alternando

Terceiro teste na placa CH32V003F4P6-EVT-R0: o LED1 e o LED2 piscam alternados a cada 250 ms (quando um acende, o outro apaga).

## Ligações

![Ligações do kit CH32V003F4P6 com NRST](../ligacoes-kit-ch32v003f4p6-nrst.svg)

- Jumper do **PD0** para o **LED1** no header de LEDs da placa
- Jumper do **PC0** para o **LED2** no header de LEDs da placa
- WCH-LinkE: **SWIO/TMS → PD1**, **GND → GND**, **3V3 → 3V**
- Recomendado: **RST → PD7/NRST** (recuperação se o firmware travar o chip; PD7 fica como NRST, não usar como GPIO)
- Não ligar o USB da placa junto: ela é alimentada pelo WCH-LinkE (3V3)
- No MounRiver Studio, gravador selecionado como **WCH-LinkRV**

## Uso

O código fica em `User/main.c` nesta pasta. Crie (ou copie) o projeto MounRiver para o CH32V003F4P6 dentro desta pasta — só o `README.md` e o `User/main.c` são versionados; o resto do projeto fica no PC.
