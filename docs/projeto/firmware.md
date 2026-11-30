# Firmware

ZMK **v0.3** (`config/west.yml`), compilado pelo GitHub Actions
(`.github/workflows/build.yml` usa o workflow oficial `build-user-config.yml@v0.3`).
O repositório também é um **módulo Zephyr** (`zephyr/module.yml`, `Kconfig`, `CMakeLists.txt`,
`src/`), carregado automaticamente pelo workflow.

## `config/corne.conf` (vale para as duas metades)
| Opção | Por quê |
|---|---|
| `CLOCK_CONTROL_NRF_K32SRC_SYNTH=y` | clones sem cristal de 32 kHz. O padrão (cristal) não conecta; o oscilador RC conectava mas caía por *supervision timeout* (0x08). SYNTH gera os 32 kHz a partir do cristal de 32 MHz. |
| `ZMK_KEEP_HFXO_ON=y` | o SYNTH só é preciso com o cristal de 32 MHz sempre ligado. No USB ele fica ligado (o USB exige); na bateria o chip o desligava e a ligação BLE caía sem a placa reiniciar. ~0,25 mA. |
| `ZMK_BLE_EXPERIMENTAL_FEATURES=y` | desliga 2M PHY e permite re-parear por cima de bond antigo. |
| `ZMK_BLE_PASSKEY_ENTRY=n` | a opção acima liga a exigência de digitar PIN no teclado (impossível só com uma metade). Pareamento "Just Works". |
| `ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING/PROXY=y` | a esquerda lê a bateria da direita (aparece na OLED). |
| `ZMK_SLEEP=y`, `ZMK_IDLE_SLEEP_TIMEOUT=900000` | sono profundo após 15 min parado. |

Testados e **descartados** (não resolveram nada): `BOARD_ENABLE_DCDC=n`, `ZMK_EXT_POWER=n`,
potência do rádio −8 dBm e +8 dBm, oscilador RC.

## Módulos próprios (`src/`, opções em `Kconfig`)
| Arquivo | Opção | Função |
|---|---|---|
| `keep_hfxo_on.c` | `ZMK_KEEP_HFXO_ON` | mantém o cristal de 32 MHz ligado (correção da bateria). **Necessário.** |
| `mac_profile.c` | `ZMK_MAC_PROFILE` (padrão `y`, só na central) | liga a camada Mac quando o perfil BLE 2 está ativo, também ao ligar (o ZMK não salva camadas, mas salva o perfil). |
| `status_screen.c` | `ZMK_CUSTOM_STATUS_SCREEN` | tela OLED própria (em pé). Opções: `ZMK_STATUS_SCREEN_PORTRAIT`, `_ROTATE_270`, `_INVERT`, `_LAYER_HIGHLIGHT`. |
| `reset_reason_log.c` | `ZMK_RESET_REASON_LOG` | grava na flash o motivo dos últimos 16 reinícios (RESETREAS, USB/bateria, crash) e mostra no log USB. Diagnóstico. |
| `force_dcdc_off.c` | `ZMK_FORCE_DCDC_HV_OFF` / `_OFF` | força os DC-DC desligados e mostra como o bootloader os deixou. Diagnóstico (mostrou que já vinham desligados). |

Detalhes técnicos que custaram caro:
- Arquivos que usam headers do ZMK (`zmk/*.h`) entram com `target_sources(app PRIVATE …)`,
  porque esses includes são privados do alvo `app`.
- LVGL: o widget de texto é `LV_USE_LABEL` (o `LV_OBJ_LABEL` antigo não existe mais).
- O evento de bateria da direita (`zmk_peripheral_battery_state_changed`) está declarado em
  `zmk/events/battery_state_changed.h`.
- A rotação por software do LVGL **não funciona** com a SSD1306 (driver mono empacota 8 pixels
  por byte). A tela em pé desenha 4 quadros 32×32 e gira cada um com `lv_canvas_transform`,
  como a tela nice!view do ZMK.
- O ZMK não avisa o perfil ativo ao ligar (só na troca) — por isso o `mac_profile.c` consulta
  `zmk_ble_active_profile_index()` 2 s depois do boot.
- Com o USB ligado a um computador, o ZMK manda as teclas **pelo USB**, não pelo Bluetooth.

## Builds (`build.yaml` → arquivos em `firmware/`)
| Artefato | Uso |
|---|---|
| `corne_left-nice_nano_v2-zmk.uf2` | esquerda sem OLED |
| `corne_left_oled.uf2` | esquerda com OLED (`ZMK_DISPLAY=y`, tela custom, `LV_Z_MEM_POOL_SIZE=4096`) |
| `corne_right-nice_nano_v2-zmk.uf2` | direita normal |
| `settings_reset-nice_nano_v2-zmk.uf2` | apaga pareamentos/configurações da placa |
| `corne_left_logging.uf2` | esquerda com log pela USB (`/dev/ttyACM0`) |
| `corne_right_logging.uf2` | direita com log USB + histórico de reinícios |
| `corne_right_logging_nosleep.uf2` | teste do N: direita com log e **sem sono profundo** |

A pasta `firmware/` não vai para o git; baixe os artefatos do último build com
`gh run download <id> -D firmware/` (ou peça ao Claude).
