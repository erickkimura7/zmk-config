# zmk-config — Corne + nice!nano v2 (clone)

Firmware ZMK (v0.3) compilado via GitHub Actions.

**Memória do projeto** (estado atual, hardware, problemas e soluções): [`docs/projeto/`](docs/projeto/README.md).

O keymap completo, com desenho de cada camada, está em `config/corne.keymap`.

## Uso no dia a dia

Sistema operacional configurado como **US Internacional**.

| Quero... | Como |
|---|---|
| á é í ó ú | `'` e depois a letra |
| ã õ | `~` (Raise + ESC) e depois a letra |
| â ê ô | `^` (Raise + Y) e depois a letra |
| à | `` ` `` (Raise + TAB) e depois a letra |
| ç | `'` e depois `c` |
| `'` `"` `` ` `` `~` `^` sozinhos | a tecla e depois **Espaço** |
| Números / setas | segurar **Lower** |
| Símbolos de código | segurar **Raise** |
| F1–F12, Bluetooth, mídia | segurar **Lower + Raise** |
| CONSTANTE_EM_MAIUSCULA | tocar **CAPW** (canto inferior direito) e digitar |

### Modificadores
- **ESC** (à esquerda do A): tocar = Esc, segurar = Ctrl (Control no Mac). Ctrl+C = ESC + C.
- Polegar esquerdo de fora = Win / **Cmd**; polegar direito de fora = Alt / **Option**.
- Lower + ; / ' = aba anterior / próxima; Lower + / / CAPW = área de trabalho anterior / próxima.

### Trabalho no Mac (perfil 2)
O modo Mac liga sozinho quando o perfil Bluetooth 2 está selecionado (Lower + Raise + S),
inclusive ao acordar do sono (módulo `src/mac_profile.c`). Na mão: Lower + Raise + X.
- Cmd = polegar esquerdo de fora (Cmd+C, Cmd+clique, Cmd+Tab); Control = segurar ESC.
- Lower + Z X C V = ⌘Z ⌘X ⌘C ⌘V; Lower + N / . = início / fim da linha (⌘← / ⌘→).
- Lower + ; / ' = abas do iTerm (⌘⇧[ / ⌘⇧]); Lower + / / CAPW = Spaces (Ctrl+← / →).
- Acentos: no Mac use a fonte de entrada "U.S. International – PC".

### Bluetooth e USB
- Lower + Raise + A..G: perfil Bluetooth 1..5; Lower + Raise + ESC: apaga o perfil atual.
- Lower + Raise + H: manda as teclas pelo **USB**; + J: pelo **Bluetooth**
  (útil para carregar no PC e continuar digitando no outro por Bluetooth).

### Tela OLED (esquerda)
Firmware `corne_left_oled` (SSD1306 128x32, tela própria em `src/status_screen.c`), lida
com a tela **em pé**, 4 blocos de cima para baixo:
```
ᛒ 2 / Mac      perfil + modo atual (Mac ou Win)
PC ✓ / Base    PC conectado (USB: "USB", perfil vazio: "?") + camada (Base/Lwr/Rse/Adj)
E / 87%        bateria da esquerda
D / 64%        bateria da direita (✕ = desconectada)
```
Opções (Kconfig): `ZMK_STATUS_SCREEN_ROTATE_270` (girar para o outro lado),
`ZMK_STATUS_SCREEN_INVERT`, `ZMK_STATUS_SCREEN_LAYER_HIGHLIGHT`,
`ZMK_STATUS_SCREEN_PORTRAIT=n` (tela deitada de 2 linhas).
Sem a tela instalada, use o `corne_left` normal.

### Gravar firmware sem curto no RST
Lower + Raise + **tecla do canto inferior** (esquerda: SHIFT, direita: CAPW) entra
no bootloader da metade onde a tecla está e monta o drive `NICENANO`.
Depois: `tools/flash.sh firmware/corne_left-nice_nano_v2-zmk.uf2` (ou a da direita).

## Particularidades destes clones (Pro Micro nRF52840)
Não têm o cristal de 32 kHz do nice!nano original. Sem ajuste, o Bluetooth anuncia
mas toda conexão cai. Correções em `config/corne.conf`:
- `CLOCK_CONTROL_NRF_K32SRC_SYNTH`: relógio de 32 kHz gerado do cristal de 32 MHz;
- `ZMK_KEEP_HFXO_ON` (módulo `src/keep_hfxo_on.c`): mantém o cristal de 32 MHz
  sempre ligado; sem isso a ligação cai na bateria (no USB funcionava);
- `ZMK_BLE_PASSKEY_ENTRY=n`: pareamento sem PIN.

## Ferramentas (`tools/`)
- `keytest.py [--left|--right]`: testa todas as teclas (solda de switch/diodo).
- `flash.sh arquivo.uf2`: espera o bootloader e copia o firmware.
- `bt-pair.sh`: pareia o teclado com o Linux.
- `pinprobe/`: firmware Arduino de diagnóstico de pinos.

Diagnóstico de reinícios: o build `corne_right_logging` grava o motivo de cada
reinício na flash (`src/reset_reason_log.c`) e mostra o histórico no log USB.
