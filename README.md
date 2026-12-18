# CH32V003F4P6-Rosie-IA

Projetos e estudos com o microcontrolador **CH32V003F4P6** (TSSOP20), desenvolvidos por Geovanne (MoobTech Solutions) com a ajuda da Rosie IA.

## Hardware

- **MCU:** CH32V003F4P6 — RISC-V QingKe V2A (RV32EC), até 48 MHz, 16 KB de Flash, 2 KB de SRAM
- **Kit:** placa de avaliação CH32V003F4P6-EVT-R0 + gravador WCH-LinkE
- **IDE:** MounRiver Studio
- **Linguagem:** C, com o SDK da WCH (sem assembly)

O CH32V003F4P6 em TSSOP20 é usado aqui também como substituto do STM8S em placas existentes — a maior parte da pinagem coincide, com atenção ao pino 8 (VCAP no STM8S, PD0 no CH32) e aos pinos 10–12 (PC0/PC1/PC2).

## Projetos

| Pasta | Descrição |
|---|---|
| `01-Blink-PD0` | Primeiro teste: LED piscando no PD0 a cada 500 ms |

## Como usar

1. Crie um projeto novo no MounRiver Studio para o **CH32V003F4P6**.
2. Substitua o `User/main.c` pelo `main.c` da pasta do projeto.
3. Grave com o **WCH-LinkE** em modo RISC-V (WCH-LinkRV), ligado em SWIO (PD1), GND e 3V3.
