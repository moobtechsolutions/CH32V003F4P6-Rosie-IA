# 02 — USART com printf

Segundo teste na placa CH32V003F4P6-EVT-R0: o MCU imprime mensagens pela serial enquanto pisca o LED1.

## Ligações

Além das ligações padrão do kit (diagrama na raiz do repositório), ligar os fios da serial:

![Ligações do kit CH32V003F4P6 com NRST](../ligacoes-kit-ch32v003f4p6-nrst.svg)

- **RX do WCH-LinkE → PD5** (TX do MCU) — é por aqui que o `printf` sai
- **TX do WCH-LinkE → PD6** (RX do MCU) — só é necessário para receber dados no MCU
- Jumper do **PD0** para o **LED1** (blink continua neste projeto)

## Terminal

- O WCH-LinkE aparece no PC como uma porta serial (COMx)
- Abrir um terminal serial nessa porta em **115200 baud, 8N1**, sem controle de fluxo
- Ao gravar/resetar, devem aparecer o clock do sistema, o ChipID e o contador a cada 500 ms

## Uso

O código fica em `User/main.c` nesta pasta. Crie (ou copie) o projeto MounRiver para o CH32V003F4P6 dentro desta pasta — só o `README.md` e o `User/main.c` são versionados; o resto do projeto fica no PC. O `USART_Printf_Init(115200)` do SDK (`debug.h`) configura a USART1 no PD5/PD6 e redireciona o `printf` para ela.
