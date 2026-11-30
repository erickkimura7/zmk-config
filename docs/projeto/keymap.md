# Keymap (versão 2, 27/11/2026)

Arquivo: `config/corne.keymap`. Desenho interativo: `docs/keymap.html`.

## Decisões
- **v1 (25/11)** usava *home row mods* (segurar A/S/D/F = modificador). Foi **removida** na v2
  porque atrasava a digitação (a letra só sai ao soltar) e complicava Cmd+clique, Cmd+Tab e
  copiar/colar no Mac.
- **v2:** modificadores em teclas fixas, sem espera; atalhos de trabalho no Lower; perfil Mac
  automático no Bluetooth 2.

## Camadas (os números precisam bater com o módulo `mac_profile.c`)
| Nº | Camada | Como ativa |
|---|---|---|
| 0 | Base | sempre |
| 1 | Mac | sozinha no perfil BLE 2, ou Lower+Raise+X (vazia; só ativa a Mac Lower) |
| 2 | Lower | segurar polegar esquerdo do meio |
| 3 | Raise | segurar polegar direito do meio |
| 4 | Mac Lower | Mac + Lower (condicional) |
| 5 | Adjust | Lower + Raise (condicional) |

```
BASE
 TAB     Q  W  E  R  T     Y  U  I  O  P  BSPC
 ESC/CT  A  S  D  F  G     H  J  K  L  ;  '
 SHIFT   Z  X  C  V  B     N  M  ,  .  /  CAPW
              WIN LWR SPC  ENT RSE ALT
   ESC/CT: toque = Esc, segurar = Ctrl (Control no Mac)
   WIN = Cmd no Mac;  ALT = Option no Mac;  CAPW = Caps Word

LOWER (Windows)
       1  2  3  4  5     6     7     8     9    0      DEL
      WIN ALT CTL SFT    ←     ↓     ↑     →   ABA←   ABA→
      UNDO CUT COPY PASTE HOME PGDN PGUP END DESK← DESK→
   ABA = Ctrl+Shift+Tab / Ctrl+Tab;  DESK = Win+Ctrl+← / →

MAC LOWER (só o que muda)
   Z X C V = ⌘Z ⌘X ⌘C ⌘V;  N / . = ⌘← / ⌘→ (início/fim da linha)
   ABA = ⌘⇧[ / ⌘⇧] (iTerm);  DESK = Ctrl+← / Ctrl+→ (Spaces)

RAISE (código: shell / JS-TS / Go)
 `*  !  @  #  $  %     ^*  &  *  (  )  BSPC
 ~*  <  >  {  [  (     )   ]  }  -  =  |
     \  _  +  := =>    :   ;  "* '* ?
   * = tecla morta no US Internacional (aperte Espaço depois)

ADJUST (Lower + Raise)
 F1 … F12
 BT✕  BT1 BT2 BT3 BT4 BT5    USB  BLE  VOL- VOL+ MUTE PRTSC
 BOOT RESET MAC              PREV PLAY NEXT      RESET BOOT
   BOOT/RESET valem para a metade da tecla (esquerda: Shift, direita: CAPW)
```

## Perfis
- **1 = Windows** (Lower+Raise+A), **2 = Trabalho/Mac** (Lower+Raise+S).
- Lower+Raise+ESC apaga o pareamento do perfil atual.
- Lower+Raise+H = saída USB, +J = saída Bluetooth.

## Acentos (US Internacional)
- `'`+vogal = á é í ó ú; `'`+`c` = ç; `~`+a/o = ã õ; `^`+a/e/o = â ê ô; `` ` ``+a = à.
- Símbolo sozinho: tecla morta + Espaço.
- No Mac: fonte de entrada **U.S. International – PC** (mesmo comportamento).
- Se o Mac tiver Control↔Command trocado nos ajustes, desfazer (o teclado já manda certo).

## Macros
- `m_walrus` = `:=` (Go), `m_arrow` = `=>` (JS/TS).

## Tela OLED (esquerda, em pé, 4 blocos)
```
ᛒ 2 / Mac     perfil + modo atual (Mac ou Win)
PC ✓ / Base   PC conectado (USB: "USB", perfil vazio: "?") + camada (Base/Lwr/Rse/Adj)
E / 87%       bateria esquerda
D / 64%       bateria direita (✕ = desconectada)
```
Texto aceso sobre fundo apagado; apaga após 30 s sem digitar.
