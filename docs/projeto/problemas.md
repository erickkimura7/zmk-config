# Problemas e soluções (linha do tempo)

## 1. Primeiro firmware e gravação (16/11)
- Repo `zmk-config` criado no GitHub, ZMK v0.3, build pelo Actions; precisou do escopo
  `workflow` no `gh` (`gh auth refresh -s workflow`).
- Gravar exige entrar no bootloader com curto duplo RST↔GND; o tempo entre os toques é o que
  mais falha. Script `tools/flash.sh` espera o drive `NICENANO` e copia o `.uf2` sozinho.
- Nenhum método por software entra no bootloader nesses clones. Mais tarde foi colocada a tecla
  **Lower+Raise+canto inferior** (`&bootloader`) no keymap.

## 2. Colunas e polegares mortos (16–23/11)
- Sintoma: teclas de duas colunas inteiras e da linha dos polegares sem resposta.
- Diagnóstico: testador `tools/keytest.py`, pinça entre pinos, multímetro, e o firmware
  Arduino `tools/pinprobe` medindo as saídas: pinos `029`/`111` davam 1,8 V e 1,07 V em vez
  de 3,3 V **com a placa no PCB**.
- Achado: fuga do **VCC** para switches perto do polegar (ENT, chamado de "SPC" na época).
  Ressolda e limpeza resolveram a linha `011` e as colunas.
- Confusão importante: **os testes "da esquerda" eram na direita**. A esquerda nunca teve defeito.
- Lição: o modo "apito" do multímetro não pega fugas de centenas de Ω; usar Ω e modo diodo.

## 3. nice!nano sumindo do USB (23/11)
- O `59D4` sumia do USB quando encaixado no PCB da direita; o `91D1` funcionava no mesmo lugar.
- Causa provável: **pinos improvisados** no header fêmea. O `59D4` funciona bem na esquerda.

## 4. Switch do H preso (25/11)
- O H disparava sozinho só de encaixar o switch; outro switch resolveu. Switch com defeito.

## 5. Bluetooth não conectava (24/11)
- Sintoma: aparece na busca, mas Windows/Pi não pareiam e as metades nunca se ligam
  (`le-connection-abort-by-local`, `ConnectionAttemptFailed`).
- Causa: **clones sem cristal de 32 kHz**.
- Tentativas: RC interno → conecta mas cai (`reason 0x08`); experimental BLE → passa a pedir PIN.
- **Solução:** `K32SRC_SYNTH` + `ZMK_BLE_PASSKEY_ENTRY=n`. Confirmado com o build de log
  (`zmk-usb-logging`). Windows pareou e digitou.

## 6. Metades não pareavam depois de trocas (23–25/11)
- Pareamentos antigos guardados nas placas. **Solução:** `settings_reset` nas duas metades e
  regravar os firmwares (perde o pareamento com os PCs; parear de novo).

## 7. Direita caía na bateria (25/11)
- Sintoma: no USB perfeito; na bateria a ligação com a esquerda caía a cada 4–11 s.
- Descartados: bateria (3,6 V, VCC 3,28 V), fiação (direto no B+), DC-DC, saída VCC,
  potência do rádio (−8/+8 dBm), DC-DC deixado ligado pelo bootloader (módulo provou que não).
- Diagnóstico decisivo: módulo `reset_reason_log` mostrou que **a placa não reiniciava** —
  só o Bluetooth caía.
- **Solução:** com SYNTH, o cristal de 32 MHz precisa ficar sempre ligado; no USB ele fica,
  na bateria não. Módulo `keep_hfxo_on.c`.

## 8. Raspberry Pi não pareia (24–25/11) — em aberto
- Adaptador Cypress CYW43455, sem `sudo`. Script `tools/bt-pair.sh`. Windows e Mac funcionam.

## 9. Keymap v1 → v2 (27/11)
- Retorno de uso no Mac: atraso ao digitar, copiar/colar difícil, Cmd+clique, Cmd+Tab, abas do
  iTerm, Ctrl+C no terminal. Home row mods removidos; ver [keymap.md](keymap.md).

## 10. Tela OLED (29/11)
- Tela padrão do ZMK não mostra bateria/conexão da direita → tela própria (`status_screen.c`).
- "De pé": rotação do LVGL não funciona com a SSD1306 → quadros girados com canvas.
- Fundo aceso (difícil de ler, gasta bateria): a SSD1306 do Corne tem `inversion-on`; cores
  trocadas no código.
- Bloco da camada aceso ao segurar Lower: desligado (opção `LAYER_HIGHLIGHT`).

## 11. Tecla N travada / N fantasma (25/11 → em aberto)
Sintomas, em ciclos:
- N trava depois de um tempo parado; depois "para de funcionar"; e aperto em M , . / CAPW
  faz sair N sozinho. Às vezes volta a funcionar (reset completo, ressolda, apertar N várias
  vezes com o teclado desligado e ligado).

O que os logs mostraram (direita com `corne_right_logging`):
- A matriz lê o **N (linha 2, coluna 0 = pino 100 × pino 111) como apertado** sem ninguém tocar,
  até **60 ms depois de ligar**.
- Com o N "apertado", apertar outra tecla da linha faz o N "soltar e apertar" → o computador
  recebe um N novo (o fantasma); apertar o N não faz nada (já está "apertado").
- Uma vez ligou limpo e travou **no primeiro aperto do N**, sem nunca soltar.
- Descartado: firmware/comunicação (o que a direita lê chega certo à esquerda), socket em curto
  em repouso (OL), diodos invertidos, resíduo superficial (limpeza não resolveu).
- Padrão: **3 vezes apareceu depois de muito tempo parado**.

Hipótese atual: no **sono profundo** o ZMK deixa todas as colunas em 3,3 V contínuo para acordar
com qualquer tecla; uma **fuga fraca entre a coluna 111 e a linha 100** perto do N piora sob
tensão contínua. Alternativa: contato do **switch** ou do **socket** do N grudando.

Teste em andamento (noite 29→30/11): direita com `corne_right_logging_nosleep`.
- N ok de manhã → sono confirmado → achar a fuga (Ω e modo diodo entre furos 111 e 100,
  levantar uma perna do diodo do N, dessoldar o socket) ou manter a direita sem sono.
- N travado → trocar o switch do N; se continuar, trocar o socket.
- Se travar: **não reiniciar nada**; ligar a direita no USB do Pi e capturar o log de boot
  (ver [operacao.md](operacao.md)).

### Resultado do teste da noite (30/11)
- Com `corne_right_logging_nosleep` na bateria de 110 mAh, a direita **descarregou**: o histórico
  mostrou ~40 reinícios `POWER-ON/BROWNOUT` na bateria durante a noite (boots #31–#71). Isso causou
  a conexão indo e voltando. A estimativa de consumo sem sono foi otimista demais.
- O N também travou, mas o teste ficou inválido por causa da bateria. Como o N já tinha travado
  **no USB** (log de boot com `N on`), o **sono profundo não é a causa**. Voltar a direita para
  firmware **com** sono.
- Próximo: carregar a bateria; trocar o switch do N; se continuar, trocar o socket/diodo do N e
  procurar a fuga coluna 111 ↔ linha 100.

### Isolamento do N (30/11, manhã)
- Boot com o switch do N **fora**: `N on` 63 ms depois de ligar → não é o switch.
- Boot com o switch fora **e uma perna do diodo do N levantada**: `N on` 62 ms depois de
  ligar → também não é o socket nem o diodo do N.
- Conclusão: ligação direta **coluna 111 ↔ linha 100** em outro ponto — trilhas do PCB da
  direita ou o próprio nice!nano `91D1` (pinos `111` e `100`).
- Próximo: medir `111`↔`100` no nice!nano solto e no PCB sem o nice!nano (Ω e modo diodo);
  se nada aparecer, trocar os nice!nano entre as metades.

## Lições gerais
- Confirmar sempre **qual metade** está no USB (serial da placa em `journalctl -k`).
- Log USB (`zmk-usb-logging`) resolve em minutos o que o multímetro não mostra.
- Fugas que só conduzem como semicondutor aparecem no **modo diodo**, não no Ω.
- No USB tudo funciona: muitos problemas só aparecem na bateria/sem cabo.
