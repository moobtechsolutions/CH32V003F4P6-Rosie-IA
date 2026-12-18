# CH32V003F4P6-Rosie-IA

Projetos e estudos com o microcontrolador **CH32V003F4P6** (TSSOP20), desenvolvidos por Geovanne (MoobTech Solutions) com a ajuda da Rosie IA.

## Hardware

- **MCU:** CH32V003F4P6 — RISC-V QingKe V2A (RV32EC), até 48 MHz, 16 KB de Flash, 2 KB de SRAM
- **Kit:** placa de avaliação CH32V003F4P6-EVT-R0 + gravador WCH-LinkE
- **IDE:** MounRiver Studio
- **Linguagem:** C, com o SDK da WCH (sem assembly)

O CH32V003F4P6 em TSSOP20 é usado aqui também como substituto do STM8S em placas existentes — a maior parte da pinagem coincide, com atenção ao pino 8 (VCAP no STM8S, PD0 no CH32) e aos pinos 10–12 (PC0/PC1/PC2).

**Placa de desenvolvimento CH32V003F4P6-EVT-R0** (LED1 e LED2 no canto superior direito, header P4 logo abaixo):

![Placa CH32V003F4P6-EVT-R0](placa-ch32v003f4p6-evt-r0.jpg)

**Gravador WCH-LinkE** (pinos RX, TX, TDO, TDI e RST nesta face; SWCLK/TCK, SWDIO/TMS, GND, 3V3 e 5V na outra):

![Gravador WCH-LinkE](gravador-wch-linke.png)

**Esquemático da placa:** [esquematico-placa-ch32v003f4p6-evt-r0.pdf](esquematico-placa-ch32v003f4p6-evt-r0.pdf) — oficial da WCH (CH32V00xSCH.pdf, do pacote CH32V003EVT). LED1/LED2 são ativos em nível baixo; R4/R5 NC deixam PA1/PA2 dos headers desconectados (cristal de 24 MHz ligado direto no MCU).

## Ligações do kit

Ligações padrão entre o WCH-LinkE e a placa CH32V003F4P6-EVT-R0, válidas para todos os projetos deste repositório:

![Ligações do kit CH32V003F4P6 com NRST](ligacoes-kit-ch32v003f4p6-nrst.svg)

- Para gravar/depurar: **3V3 → 3V**, **GND → GND**, **SWDIO/TMS → PD1/SWIO**
- Recomendado: **RST → PD7/NRST** (recuperação se o firmware travar o chip; PD7 fica como NRST, não usar como GPIO)
- Opcional, só para serial/`printf`: **RX → PD5** e **TX → PD6**
- Não ligar o USB da placa junto: ela é alimentada pelo WCH-LinkE (3V3)

## Projetos

| Pasta | Descrição |
|---|---|
| `01-Blink-PD0` | Primeiro teste: LED piscando no PD0 a cada 250 ms |
| `02-USART-Printf` | Mensagens pela serial (printf no PD5, 115200) + blink |
| `03-Dois-LEDs` | LED1 (PD0) e LED2 (PC0) piscando alternados a cada 250 ms |
| `04-Display-Stetsom-60A` | Display da fonte Stetsom 60A: CH32V003F4P6 no lugar do STM8S, tensao/corrente no display triplo |
| `05-Display-Texto-MoobTech` | Teste do display da Stetsom 60A rolando o texto MOOBTECH |

## Como usar

Cada pasta numerada guarda só o `README.md` do projeto e o código em `User/main.c` — o restante do projeto MounRiver (SDK, startup, linker) fica no PC de quem desenvolve e é ignorado pelo `.gitignore`.

1. Clone este repositório.
2. Crie um projeto no MounRiver Studio para o **CH32V003F4P6** dentro da pasta do projeto (ou copie um projeto existente para lá), mantendo o `User/main.c` versionado.
3. Grave com o **WCH-LinkE** em modo RISC-V (WCH-LinkRV), ligado conforme o diagrama acima.
