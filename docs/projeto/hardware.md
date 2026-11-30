# Hardware

## Teclado
- **Corne (crkbd)** 6 colunas × 3 linhas + 3 polegares por metade (42 teclas), PCB com
  **hotswap**, diodos SMD, nice!nano encaixado em **header fêmea**.
- Os pinos do nice!nano foram **improvisados** para encaixar no header fêmea. Isso causou
  mau contato em alguns testes (placa sumindo do USB quando encaixada).
- Sem LEDs. **OLED SSD1306 128×32** instalada só na esquerda (29/11).

## Placas (clones "Pro Micro nRF52840", compatíveis com nice!nano v2)
Mesmo lote das placas do projeto `monitoramento-plantas` (bring-up em
`~/Documents/monitoramento-plantas/TESTES_BRINGUP.md`).

| Serial USB | MAC BLE | Placa do bring-up | Uso atual |
|---|---|---|---|
| `59D4C84C97C04302` | `C8:9E:8F:6C:4B:88` | nº 4 | **esquerda** |
| `91D120EB984F9278` | `E1:49:86:D7:A6:3B` | nº 3 | **direita** |

Particularidades dos clones:
- **Sem cristal de 32,768 kHz** (o nice!nano original tem). Sem ajuste no firmware, o
  Bluetooth anuncia mas toda conexão cai. Ver [firmware.md](firmware.md).
- **DC-DC:** o bootloader deixa REG0 e REG1 desligados (medido pelo módulo `force_dcdc_off`).
- **Bootloader** só entra com **curto duplo RST↔GND** em menos de ~0,5 s (ou pela tecla de
  bootloader do keymap). 1200 baud touch, `nrfutil` e `enterUf2Dfu()` **não** funcionam.
- Toques extras depois da cópia interrompem a gravação; a placa fica no bootloader (LED azul
  pulsando) — é só regravar.
- LED vermelho = carga (acende com USB). LED azul = bootloader. Na bateria, nada acende.

## Pinagem da matriz (nice!nano v2, nomes da serigrafia)
| Função | Pino Pro Micro | Serigrafia |
|---|---|---|
| Linha 0 (TAB/Q.../Y...) | 4 | `022` |
| Linha 1 (ESC/A.../H...) | 5 | `024` |
| Linha 2 (SHIFT/Z.../N...) | 6 | `100` |
| Linha 3 (polegares) | 7 | `011` |
| Colunas | 21, 20, 19, 18, 15, 14 | `031`, `029`, `002`, `115`, `113`, `111` |

- Esquerda: coluna 0 (TAB) = 21/`031` … coluna 5 (T) = 14/`111`.
- Direita: ordem invertida — coluna Y/H/N/ENT = 14/`111`, P/;// = 20/`029`, BSPC/'/CAPW = 21/`031`.
- Pinos livres no Corne: `104`, `106` (e `010`, `009`).
- Diodos `col2row`: coluna → switch → diodo (faixa para o lado da linha) → linha.
- Em cada lado do header: `B+`/RAW, `GND`, `RST`, `VCC` (VCC = 3,3 V controlado pelo P0.13).

## Baterias
- LiPo 3,7 V. A da direita tem **110 mAh** (inicialmente foi dita 350 mAh).
- Ligada direto em **B+ / B−** do nice!nano. Cheia = 4,2 V; 3,6 V ≈ 30 %.
- O nice!nano carrega a bateria pelo USB.

## OLED (esquerda)
- SSD1306 128×32 I²C, endereço `0x3C`, no conector de 4 pinos do Corne (GND, VCC, SCL, SDA).
- Atenção: muitos módulos vêm com **VCC e GND trocados**; vários PCBs têm **4 jumpers da OLED**
  que precisam ser fechados com solda.
- A definição do Corne no ZMK liga `inversion-on`: no LVGL, "branco" = pixel **apagado**.

## Defeitos físicos encontrados (todos na metade DIREITA)
Durante dias, os testes "da esquerda" eram na verdade na **direita** — a esquerda nunca teve
problema. Sempre confirmar qual metade está sendo testada.

| Defeito | Como apareceu | Situação |
|---|---|---|
| Fuga VCC ↔ switches perto do polegar (ENT) | colunas 029/111 com saída em 1–2,4 V, linha 011 morta | ressolda/limpeza resolveram a linha 011 e as colunas |
| Fuga "fraca" coluna 111 ↔ GND (só no modo diodo) | medição no multímetro | origem nunca achada |
| Switch do **H** com contato preso fechado | H disparava sozinho ao encaixar | switch trocado |
| nice!nano `59D4` sumia do USB encaixado na direita | pinos improvisados | funciona bem na esquerda |
| **Tecla N** "apertada" sozinha | ver [problemas.md](problemas.md) | em investigação |
