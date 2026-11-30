# zmk-config — Corne do Erick (ZMK)

Teclado Corne (crkbd) com ZMK **v0.3** em clones "Pro Micro nRF52840" (compatíveis com
nice!nano v2). Firmware compilado pelo GitHub Actions a cada push
(https://github.com/erickkimura7/zmk-config).

**Memória completa do projeto: `docs/projeto/`** — leia `docs/projeto/README.md` primeiro
(estado atual e pendências), depois `problemas.md` antes de investigar qualquer defeito.

## Regras para trabalhar aqui
- Sempre confirme **qual metade** está no USB pelo serial (`journalctl -k | grep SerialNumber`):
  `59D4C84C97C04302` = esquerda, `91D120EB984F9278` = direita. Já se perderam dias testando a
  metade errada.
- `tools/flash.sh` grava em qualquer placa que entrar no bootloader: deixe só a metade certa
  no USB antes de pedir o curto/atalho de bootloader.
- Nunca use `pkill -f` com um padrão que apareça na própria linha de comando (mata o próprio
  comando). Pare processos pelo PID.
- Mudanças de firmware: editar → commit → push → esperar o Actions → baixar artefatos com
  `gh run download` → gravar. Confirmar que uma opção nova entrou (tamanho/strings do binário,
  `CONFIG_*` no log do job), porque o ZMK ignora opções inválidas sem erro.
- Os erros de "header não encontrado" do editor local em `src/*.c` são normais (não há SDK do
  Zephyr no Pi); quem valida é o build do GitHub.
- Ao mudar o keymap, atualize também `docs/keymap.html` (página de consulta, publicada como
  artifact https://claude.ai/artifact/XqU8KSTQ6J4SiysTb5BNHh), `docs/projeto/keymap.md`,
  o `README.md` e o `tools/keytest.py` se códigos de tecla mudarem.
- Registre problemas novos e soluções em `docs/projeto/problemas.md` e o estado atual em
  `docs/projeto/README.md`.

## Mapa do repositório
- `config/corne.keymap`, `config/corne.conf`, `config/west.yml` — configuração ZMK.
- `build.yaml` — o que o Actions compila (firmwares normais, OLED, logging, testes).
- `zephyr/module.yml`, `Kconfig`, `CMakeLists.txt`, `src/*.c` — módulo próprio (HFXO sempre
  ligado, perfil Mac, tela OLED, diagnósticos).
- `tools/` — `flash.sh`, `keytest.py`, `bt-pair.sh`, `pinprobe/` (Arduino).
- `docs/keymap.html` — página de consulta; `docs/projeto/` — memória do projeto.
- `firmware/` — `.uf2` baixados (fora do git).
