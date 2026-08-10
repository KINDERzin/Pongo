# 🏓 Pong em C (Terminal do Windows)

Um remake do clássico jogo arcade **Pong**, desenvolvido inteiramente em **C** para rodar diretamente no terminal (prompt de comando). O projeto foca em oferecer uma experiência fluida, sem "piscar" a tela (*flicker-free*), com física dinâmica, efeitos sonoros e visual colorido.

> **Nota:** Este projeto foi feito utilizando a API nativa do Windows (`<windows.h>`) para controle de teclado assíncrono, sons e renderização. Portanto, ele é exclusivo para o sistema operacional Windows.

---

## ✨ Funcionalidades (Features)

- **Multiplayer Local:** Partidas clássicas para 2 jogadores (Teclado dividido).
- **Aceleração de Rali:** A cada rebatida nas raquetes, a velocidade do jogo aumenta, tornando os ralis longos mais desafiadores.
- **Gráficos Coloridos:** Uso de sequências ANSI para colorir os jogadores, a bola e o cenário diretamente no terminal.
- **Áudio Retrô:** Efeitos sonoros de colisão nas paredes, raquetes e pontuação utilizando a função `Beep()` do sistema.
- **Renderização Limpa:** Cursor de digitação oculto e atualização de tela otimizada (`\033[H`) para evitar engasgos visuais.
- **Sistema de Placar e Menu:** Contagem de pontos em tempo real e menu de fim de jogo para reiniciar ou sair.

---

## 🎮 Controles

| Ação | Jogador 1 (Esquerda) | Jogador 2 (Direita) |
| :--- | :---: | :---: |
| **Mover para Cima** | `W` | `Seta para Cima (↑)` |
| **Mover para Baixo** | `S` | `Seta para Baixo (↓)` |

**Menus:**
* `1` - Jogar Novamente / Confirmar
* `2` - Resetar Placar
* `3` / `ESC` - Sair do Jogo

---

## 🛠️ Como Compilar e Rodar

### Pré-requisitos
Você precisará de um compilador C instalado no seu Windows (como o **GCC** através do [MinGW](https://www.msys2.org/) ou o compilador do Visual Studio).

### Passos

1. Clone este repositório:
   ```bash
   git clone [https://github.com/SEU-USUARIO/pong-em-c.git](https://github.com/SEU-USUARIO/pong-em-c.git)
