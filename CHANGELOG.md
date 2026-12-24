# Changelog

## 0.20.0 — 2026-12-24
Pacote techno: 30 presets novos (total 765). Som, parâmetros e os 735 presets anteriores iguais à 0.19.4. Build e instalador para Windows e Mac.
- Melodic Techno (9: "MT ..."), Peak Time Techno (7: "PT ...", com acid), Hard Techno (7: "HT ...", com industrial e hardgroove) e Hypnotic Techno (7: "HY", "MIN" e "DUB"). Cada um tem a sua frase e aparece no submenu do gênero.
- Usam chop, robot/grain, distorção, LFO sincronizado (filtro, pitch, formante, volume), reverb/delay e ducking.
- Teste novo `EpinoxPresetTest` (roda no CI com os outros): confere os 765 presets contra os parâmetros reais (IDs, faixas, números inteiros nas escolhas, nomes únicos, frase preenchida); 0 falhas.
- Downloads do GitHub (artefatos) com "v" antes da versão: `EPINOX-VOX-ENGINE-v0.20.0-Windows-Installer` e `EPINOX-VOX-ENGINE-v0.20.0-Mac-Installer`.
- Não testado: no Ableton e num Mac real.

## 0.19.4 — 2026-12-24
Marca nova, no padrão do SHUTTER FX e do MOTION FX. Som, presets e parâmetros iguais à 0.19.3. Build e instalador para Windows e Mac.
- Cabeçalho: logo **EPINOX** (imagem embutida, `Assets/Logo/epinox_logo.png`) e, ao lado, **VOX ENGINE** em letras finas e geométricas, com a mesma largura, a mesma altura e a mesma base do EPINOX (ENGINE em verde neon).
- Cores: preto + verde neon dos plugins Epinox (`#39ff6a`, fundo `#06080a`); o ciano virou verde-água (`#2fe0a8`). Avisos (amarelo/vermelho) não mudaram.
- Marca num arquivo compartilhado entre os plugins Epinox (`Source/UI/EpinoxBrand.h`).
- Instaladores com a versão no nome: `EPINOX-VOX-ENGINE-v0.19.4-Windows-Setup.exe` e `EPINOX-VOX-ENGINE-v0.19.4-Mac.pkg`.
- `Tests/UiSnapshot.cpp` (opcional, `-DEPINOX_BUILD_SNAPSHOT=ON`): imagem da interface sem abrir um DAW.
- Não testado: no Ableton e num Mac real.

## 0.19.3 — 2026-12-24
Corrige o fechamento do Ableton no Windows ao abrir o plugin (o problema que a 0.19.2 tentava rastrear com o log). Som, presets, parâmetros e aparência iguais à 0.19.2. Instaladores para Windows e Mac.
- Causa (confirmada nos relatórios de crash do Ableton Live 12.0.1 de 23 e 24/12, com VOX ENGINE 0.19.0 e 0.19.2): o JUCE 8 desenha a janela com Direct2D; com o driver de vídeo antigo do PC (NVIDIA GT 750M, driver 353.62 de 2015) o driver quebra em `nvwgf2umx.dll` segundos depois de abrir o plugin e leva o Ableton junto. A mesma causa derrubava o EPINOX MIDI, o MOTION FX e o TEXTURE FX.
- Correção: no Windows a janela passa a ser desenhada por software (GDI). O CMake ajusta o JUCE baixado (`cmake/EpinoxSoftwareRenderer.cmake`) e para o build se o trecho do JUCE mudar.
- Mac não muda.
- Não testado no Ableton nem no PC onde o crash acontecia.
