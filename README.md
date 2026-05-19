# Zé Colmeia: Pegue o Mel (Catch Game 2D) 🍯🐻

Este é um projeto desenvolvido para a disciplina de **Computação Gráfica (2026.1)**. O objetivo é implementar um jogo 2D simples utilizando **C++**, **OpenGL** e **FreeGLUT**, focando em conceitos de transformações geométricas, animação, detecção de colisões AABB e interatividade.

## Discentes
José Victor Cruz Rebouças e Luiz Carlos Gonçalves Lima dos Santos

## 📖 Sobre o Jogo

Inspirado no clássico personagem Zé Colmeia, o jogador controla o urso na parte inferior da tela e deve capturar os potes de mel que caem do topo da floresta.

### Elementos do Jogo:

- **🍯 Pote de Mel:** O objetivo principal. Cada pote capturado soma **+1 ponto**. Se um pote atingir o chão, você perde **-1 vida**.
- **🧺 Cesta de Piquenique:** Um item raro e valioso! Capturá-la garante **+3 pontos**.
- **🐝 Enxame de Abelhas:** Perigo! Se o Zé Colmeia tocar nas abelhas, perde **-1 vida**. (Não há penalidade se elas passarem direto).

## 🎮 Controles

| Tecla           | Ação                               |
| --------------- | ---------------------------------- |
| `Seta Esquerda` | Move o Zé Colmeia para a esquerda  |
| `Seta Direita`  | Move o Zé Colmeia para a direita   |
| `R`             | Reinicia o jogo após o Fim de Jogo |
| `ESC`           | Sai do jogo                        |

## 🚀 Como Executar

### Pré-requisitos
Você precisará ter instalado o compilador `g++` e as bibliotecas do OpenGL/FreeGLUT e SDL2. No Ubuntu/Debian, você pode instalar com:

```bash
sudo apt-get update
sudo apt-get install build-essential freeglut3-dev libglu1-mesa-dev libgl1-mesa-dev libsdl2-dev libsdl2-mixer-dev
```

### Compilação e Execução
1. Clone o repositório ou baixe os arquivos.
2. No terminal, navegue até a pasta do projeto.
3. Compile o código com o seguinte comando:

```bash
g++ main.cpp -o catch_game -lGL -lGLU -lglut -lSDL2 -lSDL2_mixer
```

4. Execute o jogo:

```bash
./catch_game
```

## 🛠️ Tecnologias e Conceitos Aplicados
- **Linguagem:** C++
- **Interface Gráfica:** OpenGL / FreeGLUT
- **Áudio:** SDL2 / SDL2_mixer (Multiplataforma)
- **Renderização:** Primitivas geométricas (`GL_POLYGON`, `GL_QUADS`, `GL_TRIANGLES`).
- **Colisão:** Algoritmo AABB (Axis-Aligned Bounding Box).
- **HUD:** Renderização de texto bitmap para pontuação e vidas.
- **Dificuldade:** Sistema de aceleração progressiva da queda dos itens conforme a pontuação aumenta.
