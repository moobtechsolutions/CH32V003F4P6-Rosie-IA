# 04-Display-Stetsom-60A

**Versão 1.0.0 (básica)** — 2026-12-18. Animação MOOBTECH ao ligar, voltímetro calibrado em 14.4 (CAL_TENSAO 1012), amperímetro utilizável com oscilação a ajustar depois, ponto decimal original ligado ao DEZ (ponto da unidade aceso junto, em investigação).

**Versão final para gravar** — ao ligar, rola o texto **MOOBTECH** uma vez no display (animação de ligação) e depois entra na operação normal alternando tensão e corrente. — mapa de pinos corrigido (SEG_F no PC0/pino 10, AD0 no PD6/pino 3 canal 6, AD1 no PD3/pino 20 canal 4), `MODO_TESTE 0`, leitura normal alternando tensão e corrente a cada 3 s. Para conferir os segmentos, mudar `MODO_TESTE` para 1 mostra 8.8.8 fixo.

Firmware em C para o **CH32V003F4P6 (TSSOP20)** substituir o **STM8S003F3P6** original do display da fonte **Stetsom 60A**, reproduzindo a função original: display triplo azul multiplexado alternando **tensão** e **corrente**, com LEDs indicadores LD4 (TENSÃO) e LD3 (CORRENTE).

## Esquema unificado

Redesenho juntando os blocos do esquema original (alimentação, voltímetro, amperímetro, MCU, display e LEDs):

![Esquema unificado do display Stetsom 60A](esquema-display-stetsom-60a.png)

## Hardware original (do esquema da fonte)

- **Alimentação do MCU:** U9 LM78L05, +12V → +5V. O CH32V003 trabalha de 2,7V a 5,5V, roda direto nos +5V.
- **Voltímetro (AD1):** divisor R50 3K3/1% + R52 1K/1% sobre o +12V, filtro C41 1 µF. Tensão = AD1 × 4,3.
- **Amperímetro (AD0):** shunt R4 de 0,00235 Ω (cuprothal) + amplificador de corrente **CS30AL** (ganho fixo de 20 V/V). AD0 = 0,047 V/A — 60 A geram 2,82 V no AD0.
- **Display:** triplo azul de ânodo comum. Dígitos CEN/DEZ/UN por transistores BC807 (PNP, bases com 4K7), segmentos A–G com 330R. Tudo ativo em nível baixo.
- **Ponto decimal:** sem pino próprio — R27 (330R) liga o DP ao sinal DEZ, então o ponto acende junto com o dígito do meio. Formato fixo **XX.X**.
- **LEDs TENSÃO/CORRENTE:** LD4 e LD3 em série entre +5V e GND, MCU controla o nó do meio (sinal LED): 0 = TENSÃO, 1 = CORRENTE.
- **Botão S1:** ligado ao pino 18 (SWIM), marcado N/C (não montado). Por isso a alternância tensão/corrente é automática no firmware.

## Mapa de pinos STM8S → CH32V003F4P6

O número do pino é o mesmo; muda o nome da porta em alguns casos.

| Pino | STM8S | Função | CH32V003 |
|---|---|---|---|
| 1 | PD4 | SEG_A | PD4 |
| 2 | PD5 | — | PD5 |
| 3 | PD6 | AD0 (corrente) | PD6, ADC canal 6 |
| 4 | NRST | reset (CN4) | PD7/NRST |
| 5 | PA1 | UN | PA1 |
| 6 | PA2 | — | PA2 |
| 7 | VSS | GND | GND |
| 8 | VCAP | C47 1 µF | **PD0 — remover o C47 da placa** |
| 9 | VDD | +5V | VDD |
| 10 | PA3 | SEG_F | PC0 |
| 11 | PB5 | DEZ | **PC1** |
| 12 | PB4 | CEN | **PC2** |
| 13 | PC3 | SEG_B | PC3 |
| 14 | PC4 | SEG_G | PC4 |
| 15 | PC5 | SEG_D | PC5 |
| 16 | PC6 | SEG_E | PC6 |
| 17 | PC7 | SEG_C | PC7 |
| 18 | PD1/SWIM | gravação (CN4) + S1 | **PD1/SWIO** |
| 19 | PD2 | LED tensão/corrente | PD2 |
| 20 | PD3 | AD1 (tensão) | PD3, ADC canal 4 |

## Comportamento do firmware

- Multiplexação dos 3 dígitos a 2 ms por dígito (ciclo de 6 ms).
- Leitura dos dois canais do ADC (10 bits, referência = VDD 5V) com média de 16 amostras, atualizada a cada ~0,5 s.
- Mostra tensão por 3 s (LED TENSÃO aceso), depois corrente por 3 s (LED CORRENTE aceso), alternando.
- Valor em décimos, formato XX.X, centena apagada quando zero.
- Calibração fina pelos defines `CAL_TENSAO` e `CAL_CORRENTE` no início do `main.c` (1000 = sem ajuste).

## Gravação

Pelo conector **CN4** da placa: pino 1 = +5V, pino 2 = SWIO, pino 3 = GND, pino 4 = NRST. Ligar o WCH-LinkE (SWDIO/TMS → pino 2, GND → pino 3, RST → pino 4) e alimentar a placa pela própria fonte ou pelo 3V3/5V do gravador no pino 1 — nunca os dois ao mesmo tempo.

Diagrama de ligações do kit de desenvolvimento: [ligacoes-kit-ch32v003f4p6-nrst.svg](../ligacoes-kit-ch32v003f4p6-nrst.svg)

