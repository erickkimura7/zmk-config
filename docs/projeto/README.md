# Memória do projeto — Corne ZMK

Registro de tudo o que foi feito neste teclado: hardware, firmware, keymap, problemas
e como foram resolvidos. Comece por aqui.

| Arquivo | Conteúdo |
|---|---|
| [hardware.md](hardware.md) | placas nice!nano (clones), PCB, pinos, baterias, OLED, defeitos físicos |
| [firmware.md](firmware.md) | configuração do ZMK, módulos próprios em `src/`, builds do `build.yaml` |
| [keymap.md](keymap.md) | camadas, perfis Windows/Mac, acentos, atalhos, tela OLED |
| [problemas.md](problemas.md) | linha do tempo de cada problema, diagnóstico e solução |
| [operacao.md](operacao.md) | como gravar, testar teclas, ler logs, parear, resetar |

Página de consulta do keymap (com busca): https://claude.ai/artifact/XqU8KSTQ6J4SiysTb5BNHh
(cópia local: `docs/keymap.html`).

## Estado atual (29/11/2026, 23:51)

| Metade | nice!nano | Firmware gravado |
|---|---|---|
| Esquerda (central) | `59D4C84C97C04302` | `corne_left_oled` — keymap v2, perfil Mac, tela OLED em pé |
| Direita (periférica) | `91D120EB984F9278` | `corne_right_logging_nosleep` — **teste**: com log USB e sem sono profundo |

- Repositório: https://github.com/erickkimura7/zmk-config (público), ZMK fixado na **v0.3**,
  compilado pelo GitHub Actions a cada push.
- Perfis Bluetooth: **1 = Windows**, **2 = Trabalho (Mac)**.
- Sistema operacional: **US Internacional** (Windows) / **U.S. International – PC** (Mac).

## Em aberto

1. **Tecla N da direita trava** (fica "apertada" sozinha, gera N fantasma ao apertar M , . / CAPW,
   para de responder). Acontece depois de **muito tempo parado**. Teste em andamento: direita
   sem sono profundo durante a noite de 29→30/11. Ver [problemas.md](problemas.md#11-tecla-n-travada--n-fantasma).
   - Se o N funcionar de manhã: o sono profundo é o gatilho → corrigir a fuga coluna 111 ↔
     linha 100 na placa (ou manter a direita sem sono, ~4–5 dias de bateria com 110 mAh).
   - Se travar mesmo sem sono: trocar o switch do N; depois o socket hotswap.
2. Depois do N resolvido: voltar a direita para o firmware normal `corne_right`.
3. Raspberry Pi não pareia por Bluetooth (Windows e Mac pareiam). Baixa prioridade.
4. Ideias: tela OLED apagando mais rápido (bateria), fonte menor, medir duração real da bateria.
