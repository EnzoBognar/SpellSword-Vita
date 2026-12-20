# Spell Sword — PS Vita

Port não oficial do jogo Spell Sword (2012).

**Portado por Boggy**

[English documentation](README.md)

## Sobre

Spell Sword é um jogo de ação e plataforma com gráficos
em pixel art, cartas mágicas, equipamentos, missões
e arenas de sobrevivência.

Este projeto adapta a versão Android original ao PS Vita,
com controles físicos, interface personalizada e
otimizações de desempenho e áudio.

## Estado do projeto

- Versão atual: 0.9.0
- Estado: Desenvolvimento final
- Versão 1.0.0: Aguardando artes e testes finais

## Requisitos

- PS Vita habilitado para homebrew
- VitaShell
- APK original compatível, versão 1.0.5 (armeabi)
- Python 3.8 ou superior
- FFmpeg

Nenhum arquivo proprietário do jogo é distribuído.

## Preparação dos dados

Coloque sua cópia do APK na pasta tools.

### Windows

```powershell
winget install -e --id Python.Python.3.12
winget install -e --id Gyan.FFmpeg
```

Reabra o PowerShell e execute:

```powershell
cd tools
py -3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
```

### Linux

Ubuntu e Debian:

```bash
sudo apt update
sudo apt install python3 ffmpeg
```

Fedora:

```bash
sudo dnf install python3 ffmpeg
```

Arch Linux:

```bash
sudo pacman -S python ffmpeg
```

Execute:

```bash
cd tools
python3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
```

### macOS

```bash
brew install python ffmpeg
cd tools
python3 prepare_spellsword.py "Spell_Sword_v1.0.5_armeabi.apk"
```

## Instalação

Quando o VPK estiver disponível:

1. Prepare os dados utilizando o script.
2. Copie a pasta spellsword para ux0:data/.
3. Instale o VPK utilizando o VitaShell.
4. Inicie o jogo pelo LiveArea.

Estrutura esperada:

```text
ux0:data/spellsword/
├── game.apk
├── libspellsword.so
├── original-assets/
├── audio-pcm/
├── files/
└── external/
```

São necessários aproximadamente 130 MiB de armazenamento
para os dados do jogo.

## Controles dos menus

| Botão | Função |
|-------|--------|
| Direcional | Navegação e seleção |
| X | Confirmar |
| O | Cancelar ou retornar |
| L / R | Alternar abas quando aplicável |
| Analógico esquerdo | Navegação ou rolagem |

## Logs

A criação de logs é desabilitada a cada inicialização.
Para habilitar, acesse Options e ative Create Logs.

## Reset Data

Disponível no menu Cheats.

Esta função exige confirmação, apaga o progresso salvo
e encerra o jogo após a conclusão.

Faça backup do save antes de utilizar essa função.

## Créditos

- Boggy — Port e adaptação para PS Vita
- FireFruitForge — Desenvolvimento original
- Everplay — Publicação original
- Colaboradores do VitaSDK e vitaGL
- Comunidade homebrew do PS Vita

## Aviso legal

Este é um projeto não oficial, sem afiliação com a Sony
ou os desenvolvedores originais.

Todos os direitos sobre o jogo original pertencem
aos respectivos proprietários.

O usuário deve fornecer sua própria cópia do jogo.

Consulte o README em inglês para os checksums,
informações adicionais e solução de problemas.
