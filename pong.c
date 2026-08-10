#include <windows.h>
#include <stdio.h>
#include <conio.h>

#define ALTURA 24
#define LARGURA 80
#define RESET "\033[0m"
#define AZUL "\033[34m"
#define VERMELHO "\033[31m"
#define CINZA "\033[37m"
#define AMARELO "\033[33m"

void inicializa_campo(char campo[ALTURA][LARGURA]) {
   for(int i = 0; i < ALTURA; i++) {
         for(int j = 0; j < LARGURA; j++) {
            //CAMPO
            if(i == 0 || i == ALTURA - 1 || j == 0 || j == LARGURA - 1) {
               campo[i][j] = '#';
            }
            else if(i > 0 && i < ALTURA - 1 && j == LARGURA / 2) {
               campo[i][j] = ':';
            }
            else if(i == ALTURA / 2 && j == LARGURA / 2) {
               campo[i][j] = 'O';
            }
            else {
               campo[i][j] = ' ';
            }
            
            //RAQUETE
            if((j == 2 || j == LARGURA - 3) && i >= (ALTURA / 2) - 2 && i <= (ALTURA / 2) + 1) {
                  campo[i][j] = '|';
            }
         }
   }
}

int main() {
   // CAMPO
   char campo[ALTURA][LARGURA]; // Y e X
   // BOLA
   int posX, posY; // Centro do campo
   int posAntX, posAntY;   // Posicao anterior da bola
   int dirX, dirY; // Diagonal superior a direita
   // RAQUETES
   int tam_raquete = 4;    // Tamanho da raquete
   int raq1Y, raq2Y;       // Posicao Y das raquetes
   int raq1Yant, raq2Yant; // Posicao Y anterior das raquetes
   // CONFIGS GAME
   int fim_partida;
   int opcao = 0;
   int placar1 = 0, placar2 = 0;
   int velocidade;

   do {
      inicializa_campo(campo);

      // Posicao inicial das raquetes
      raq1Y = ALTURA / 2 - 2;
      raq2Y = ALTURA / 2 - 2;
      // Posicao inicial da bola
      posX = LARGURA / 2; 
      posY = ALTURA / 2;
      // Direcao inicial da bola1
      dirX = 1;
      dirY = 1;

      velocidade = 30;

      // Config do loop do jogo
      fim_partida = 0;

      
      // Loop que mantem o game rodando
      while(!fim_partida) {
         printf("\033[?25l"); // Desabilita o cursor
         printf("PLACAR: JOGADOR 1 [%d] X [%d] JOGADOR 2\n\n", placar1, placar2);
         while (_kbhit()) {
            _getch();
         }
         printf("\033[H");
         Sleep(velocidade * 0.001); // Pausa o jogo por 0.1 segundos

         // === DESENHO ===
         //Desenha os elementos do campo  
         for(int i = 0; i < ALTURA; i++) {
            for(int j = 0; j < LARGURA; j++) {
               if(campo[i][j] == '|') {
                  if(j < LARGURA / 2)
                     printf(AZUL"%c"RESET, campo[i][j]);
                  else
                     printf(VERMELHO"%c"RESET, campo[i][j]);
               }
               else if(campo[i][j] == '#') {
                  printf(CINZA"%c"RESET, campo[i][j]);
               }
               else if(campo[i][j] == ':') {
                  printf(CINZA"%c"RESET, campo[i][j]);
               }
               else if(campo[i][j] == 'O') {
                  printf(AMARELO"%c"RESET, campo[i][j]);
               }
               else if(campo[i][LARGURA / 2] == ' ' && i > 0 && i < ALTURA - 1) {
                  campo[i][LARGURA / 2] = ':';
                  printf(CINZA"%c"RESET, campo[i][LARGURA / 2]);
               }   
               else
                  printf("%c", campo[i][j]);
                  
            }
               if (i < ALTURA - 1) 
                  printf("\n");
         }

         // === MOVIMENTAÇÃO ===
         // MOVIMENTAÇÃO JOGADOR 1
         if(GetAsyncKeyState('W') & 0x8000) // UP
            if(raq1Y > 1) {
               for(int i = 0; i < tam_raquete; i++)
                  campo[raq1Y + i][2] = ' ';
               
               raq1Y--;

               for(int i = 0; i < tam_raquete; i++)
                  campo[raq1Y + i][2] = '|';
            }
         if(GetAsyncKeyState('S') & 0x8000) // DOWN
            if(raq1Y < 19) {
               for(int i = 0; i < tam_raquete; i++)
                  campo[raq1Y + i][2] = ' ';

               raq1Y++;

               for(int i = 0; i < tam_raquete; i++)
                  campo[raq1Y + i][2] = '|';
            }
         // MOVIMENTAÇÃO JOGADOR 2
         if(GetAsyncKeyState(VK_UP) & 0x8000) // UP
            if(raq2Y > 1) {
               for(int i = 0; i < tam_raquete; i++)
                  campo[raq2Y + i][LARGURA - 3] = ' ';

               raq2Y--;

               for(int i = 0; i < tam_raquete; i++)
                  campo[raq2Y + i][LARGURA - 3] = '|';
               
            }
         if(GetAsyncKeyState(VK_DOWN) & 0x8000) // DOWN
            if(raq2Y < 19) {
               for(int i = 0; i < tam_raquete; i++)
                  campo[raq2Y + i][LARGURA - 3] = ' ';

               raq2Y++;

               for(int i = 0; i < tam_raquete; i++)
                  campo[raq2Y + i][LARGURA - 3] = '|';
            }
         

         // sleep(0.001); // Pausa o jogo por 0.1 segundos

         // === MOVIMENTAÇÃO BOLA ===
         // Teto e chão
         if(posY == 1) { // Colisão com a parede superior
            dirY = 1;
            Beep(400, 15);
         }
         else if(posY == ALTURA - 2) { // 0 -> (ALTURA - 1), então ALTURA - 2 é a  posição anterior a parede
            dirY = -1;
            Beep(400, 15);
         }
         // Raquetes
         if(campo[posY][posX-1] == '|' && posX < LARGURA / 2) { // Raquete do jogador 1
            dirX = 1;
            Beep(750, 20);

            if(velocidade > 8) velocidade -=2;
         }   
         else if(campo[posY][posX+1] == '|' && posX > LARGURA / 2) { // Raquete do jogador 2
            dirX = -1; 
            Beep(750, 20);

            if(velocidade > 8) velocidade -=2;
         }

         
         
         // Salva a posição anterior
         posAntX = posX;
         posAntY = posY;
         
         // Calcula a nova posição da bola
         posX += dirX;
         posY += dirY;
         
         // Atualiza a posicação no campo
         campo[posAntY][posAntX] = ' '; // Apaga a bola
         campo[posY][posX] = 'O';       // Desenha a bola na nova posição
      
         // === PLACAR ===
         // Cálculo do ponto
         if(posX <= 0 || posX >= LARGURA - 1) {
            Beep(200, 150);

            if(posX <= 0) 
               placar2++;
            else
               placar1++;

            fim_partida = 1;
            break;
         }
      }
      printf("\033[?025h"); // Habilita o cursor
   
      system("cls");
      printf("\t[1] Jogar novamente\n");
      printf("\t[2] Resetar placar\n");
      printf("\t[3] Sair do jogo\n");
      printf("\nEscolha uma opcao: ");
      scanf("%d", &opcao);

      // int aguardando_tecla = 1;
      // while(aguardando_tecla) {
      //    if(GetAsyncKeyState('1') & 0x8000) {
      //       opcao = 1;
      //       aguardando_tecla = 0;
      //    }
      //    else if(GetAsyncKeyState('2') & 0x8000 || GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
      //       opcao = 2;
      //       aguardando_tecla = 0;
      //    }
      //    sleep(50);
      // }

      switch(opcao) {
         case 1:
            system("cls");
            break;
         case 2:
            placar1 = 0;
            placar2 = 0;
            system("cls");
            break;
         case 3:
            printf("PLACAR FINAL: JOGADOR 1 [%d] X [%d] JOGADOR 2\n", placar1, placar2);
            printf("\tSaindo...\n");
            break;
         default:
            break;
      }
   } while(opcao != 3);
}