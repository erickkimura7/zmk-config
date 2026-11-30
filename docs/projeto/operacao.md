# Operação

## Gravar firmware
1. Baixar os artefatos do último build: `gh run download <id> -D firmware/`
   (lista: `gh run list --limit 1`).
2. Deixar o script esperando: `tools/flash.sh firmware/<arquivo>.uf2` (espera 5 min;
   grava em **qualquer** placa que entrar no bootloader — deixe só a metade certa no USB).
3. Entrar no bootloader:
   - pelo teclado: **Lower + Raise + Shift** (esquerda) ou **+ CAPW** (direita);
   - sem firmware de teclado (ex.: depois do `settings_reset`): curto duplo **RST↔GND**,
     rápido como um clique duplo (fio preso no GND, dois toques no RST).
4. Conferir: `lsusb` mostra `1d50:615e` (ZMK). Esquerda aparece como "Corne", direita sem nome.

Identificar a placa: `journalctl -k --since "-5 min" | grep SerialNumber`
(`59D4…` = esquerda, `91D1…` = direita).

## Reset completo (pareamentos)
Gravar `settings_reset` e depois o firmware normal, **nas duas metades**. Depois remover o
"Corne" do Bluetooth dos computadores e parear de novo (Lower+Raise+A / S).

## Testar teclas
`python3 ~/Documents/zmk-config/tools/keytest.py` com a esquerda no USB do Pi:
- sem argumento: as duas metades (direita conectada por Bluetooth);
- `--left`: só a esquerda; `--right`: direita rodando o firmware da ESQUERDA (teste de bancada).
Rodar num terminal próprio (não pelo `!` do Claude, que não atualiza a tela).

## Logs pela USB
Gravar um build `*_logging` e ler a serial:
```
stty -F /dev/ttyACM0 115200 raw -echo; cat /dev/ttyACM0
```
- Eventos da matriz: `kscan_matrix_read: Sending event at L,C state on/off`
  (direita: linha 2 col 0 = N, col 1 = M ...).
- Conexão entre metades (log da esquerda): `split_central_subscribe`, `Battery level: N`,
  `disconnected ... reason 0x08`.
- Histórico de reinícios (direita `corne_right_logging`): linhas `reset_reason: boot #...`.
- Bateria da direita vista pela esquerda: `grep "Battery level"`.

Capturar o **boot** (ex.: ver se o N já liga "apertado"): deixar um laço lendo a porta mesmo
se ela reiniciar, e então tirar/colocar o cabo da direita:
```
end=$((SECONDS+90)); while [ $SECONDS -lt $end ]; do [ -e /dev/ttyACM0 ] && \
  { stty -F /dev/ttyACM0 115200 raw -echo; timeout $((end-SECONDS)) cat /dev/ttyACM0; }; sleep 0.2; done
```

## Bluetooth
- Perfil 1 = Windows, 2 = Mac. Pareamento sem PIN.
- Com o cabo USB num computador, as teclas vão pelo USB. Para usar Bluetooth carregando:
  Lower+Raise+J.
- Pi: `tools/bt-pair.sh` (ainda não funciona com o adaptador do Pi).

## Bateria
- Medir com multímetro em B+/B− **sem USB** (com USB mede o carregador).
- Pela tela: `E xx%` / `D xx%` (com USB marca ~100 %).
- Estimativas (não medidas): direita ~semanas com sono; sem sono ~4–5 dias (110 mAh).
  Esquerda com OLED ~1 semana.
