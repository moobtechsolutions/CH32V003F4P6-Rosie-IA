# 05-Display-Texto-MoobTech

Teste do display triplo azul da fonte Stetsom 60A com o CH32V003F4P6 no lugar do STM8S original: rola o texto **MOOBTECH** nos 3 dígitos, da direita para a esquerda.

## Como funciona

- Cada letra é desenhada com os 7 segmentos (M, O, B, T, E, C, H em aproximação de display de 7 segmentos).
- A janela de 3 dígitos avança a cada ~360 ms (`CICLOS_POR_PASSO`), com espaços nas pontas para o texto entrar e sair por completo.
- Multiplexação CEN/DEZ/UN a 2 ms por dígito, mesmo mapa de pinos corrigido do projeto 04 (SEG_F no PC0/pino 10).
- O ponto decimal acende junto com o dígito do meio, como no projeto original.
- LED de TENSÃO aceso durante o teste.

## Uso

1. Pull origin no GitHub Desktop.
2. Copiar um projeto MounRiver existente para dentro desta pasta sem substituir o `User/main.c`.
3. Compilar com F7 e gravar pelo CN4 da placa (SWDIO pino 2, GND pino 3, RST pino 4; alimentação pela fonte ou pelo 5V do WCH-LinkE no pino 1, nunca os dois).

Ligações do kit: [../ligacoes-kit-ch32v003f4p6-nrst.svg](../ligacoes-kit-ch32v003f4p6-nrst.svg)
