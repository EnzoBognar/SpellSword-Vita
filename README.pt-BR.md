# Spell Sword — PS Vita
[English](README.md)

Port não oficial de Spell Sword para PS Vita, desenvolvido por Boggy. Versão 1.0.0, com testes de instalação limpa e funcionamento no console concluídos.

## Instalação rápida (recomendada)

1. Baixe `Spell-Sword-1.0.0.vpk` e `spellsword.zip` na [release atual](https://github.com/EnzoBognar/SpellSword-Vita/releases/tag/v1.0.0).
2. Extraia o ZIP e copie a pasta `spellsword` para `ux0:data/`.
3. Instale o VPK pelo VitaShell.
4. Inicie o Spell Sword pelo LiveArea.

Spell Sword não está mais disponível comercialmente, segundo o responsável pelo port. Python, FFmpeg e um APK separado não são necessários neste método.

Faça backup dos saves existentes antes de atualizar.

## Requisitos para preparação manual dos dados
PS Vita habilitado para homebrew, VitaShell, APK original Spell Sword 1.0.5 armeabi obtido legalmente, Python 3.8+ e FFmpeg no PATH.

## Instalação alternativa (preparação manual)
1. Baixe o VPK e SpellSword-Data-Tools.zip na [release v1.0.0](https://github.com/EnzoBognar/SpellSword-Vita/releases/tag/v1.0.0).
2. Extraia a ferramenta e coloque seu APK na mesma pasta. Alternativamente use a pasta `tools/` do repositório.
3. Instale Python e FFmpeg (Windows: `winget install Python.Python.3.12` e `winget install Gyan.FFmpeg`; Ubuntu/Debian: `sudo apt install python3 ffmpeg`; macOS: `brew install python ffmpeg`). Abra um terminal nessa pasta.
4. Execute o comando abaixo (no Windows substitua `python3` por `py -3`).

```sh
python3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
```
5. Copie a pasta `spellsword` gerada para `ux0:data/` e instale o VPK pelo VitaShell. Não sobrescreva saves existentes; faça backup antes de atualizar.

A ferramenta gera 199 arquivos de jogo, aproximadamente 130 MiB. Windows e macOS não foram validados no ambiente de lançamento.

## Controles e recursos
D-pad e analógico esquerdo para navegação, X para confirmar, O para voltar, L/R para abas, toque nas telas compatíveis. Missões, Endless, loja, áudio, saves e cheats. Create Logs inicia desativado a cada execução. Reset Data no menu Cheats apaga o save após confirmação. Não há configuração de remapeamento de botões.

## Licença e créditos
O port é licenciado sob GPL-3.0-only. A ferramenta independente de preparação permanece sob MIT; componentes de terceiros mantêm suas licenças. Artes distribuídas com autorização declarada pelo responsável. O conteúdo original do jogo não está abrangido pela licença GPL do port e mantém seus respectivos direitos autorais. Projeto não afiliado à Sony ou aos criadores do jogo.

## APK SHA-256
`d1b5e856d759022a434b6aea4af4b8828e2bea0cd32eabf2694b258531ce5fa0`

## Data layout
```
ux0:data/spellsword/
  game.apk
  libspellsword.so
  original-assets/
  audio-pcm/
  files/
  external/
```

[BUILD](BUILD.md) · [RELINK](RELINK.md) · [CREDITS](CREDITS.md) · [Third-party notices](THIRD_PARTY_NOTICES.md) · [License](LICENSE) · [Changelog](CHANGELOG.md)

## Compatibilidade com o jogo original

| Propriedade | Valor esperado |
|---|---|
| Versão Android | Spell Sword 1.0.5 |
| Arquitetura | armeabi |
| Tamanho do APK | 18.778.121 bytes |
| SHA-256 da libspellsword.so | `a0ab92a9a27a6d5e8d39fcbaa03e0b87e23a9fea61d8ffa17ce863358707416c` |

## Integridade dos downloads

No Linux, baixe os arquivos da release e o SHA256SUMS.txt
na mesma pasta e execute:

    sha256sum -c SHA256SUMS.txt

Os pacotes de código-fonte do vitaGL e de revinculação
são destinados aos desenvolvedores e não são necessários
para jogar.
