#include <windows.h>
#include <stdio.h>
#include <conio.h>

#define ALTURA 24
#define LARGURA 80

void inicializa_campo(char campo[ALTURA][LARGURA]) {
   for(int i = 0; i < ALTURA; i++) {
         for(int j = 0; j < LARGURA; j++) {
            //CAMPO
            if(i == 0 || i == ALTURA - 1 || j == 0 || j == LARGURA - 1) {
               campo[i][j] = '#';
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
   char campo[ALTURA][LARGURA]; // Y e X
   int posX = LARGURA / 2, posY = ALTURA / 2; // Centro do campo
   int posAntX, posAntY;   // Posicao anterior da bola
   int dirX = 1, dirY = 1; // Diagonal superior a direita
   int tam_raquete = 4;    // Tamanho da raquete
   int raq1Y = ALTURA / 2 - 2, raq2Y = ALTURA / 2 - 2; // Posicao Y das raquetes
   int raq1Yant, raq2Yant;                             // Posicao Y anterior das raquetes

   inicializa_campo(campo);
   campo[posY][posX] = 'O'; // Desenha a bola no centro do campo

   // Loop que mantem o game rodando
   while(1) {
      while (_kbhit()) {
         _getch();
      }
      printf("\033[H");
      //Desenha os elementos do campo  
      for(int i = 0; i < ALTURA; i++) {
         for(int j = 0; j < LARGURA; j++)
            printf("%c", campo[i][j]);
         
            if (i < ALTURA - 1) 
            printf("\n");
      }

      if(GetAsyncKeyState('W') & 0x8000)
         if(raq1Y > 1) {
            for(int i = 0; i < tam_raquete; i++)
               campo[raq1Y + i][2] = ' ';
            
            raq1Y--;

            for(int i = 0; i < tam_raquete; i++)
               campo[raq1Y + i][2] = '|';
         }
      if(GetAsyncKeyState('S') & 0x8000)
         if(raq1Y < 17) {
            for(int i = 0; i < tam_raquete; i++)
               campo[raq1Y + i][2] = ' ';

            raq1Y++;

            for(int i = 0; i < tam_raquete; i++)
               campo[raq1Y + i][2] = '|';
         }
      if(GetAsyncKeyState(VK_UP) & 0x8000)
         if(raq2Y > 1) {
            for(int i = 0; i < tam_raquete; i++)
               campo[raq2Y + i][LARGURA - 3] = ' ';

            raq2Y--;

            for(int i = 0; i < tam_raquete; i++)
               campo[raq2Y + i][LARGURA - 3] = '|';
            
         }
      if(GetAsyncKeyState(VK_DOWN) & 0x8000)
         if(raq2Y < 17) {
            for(int i = 0; i < tam_raquete; i++)
               campo[raq2Y + i][LARGURA - 3] = ' ';

            raq2Y++;

            for(int i = 0; i < tam_raquete; i++)
               campo[raq2Y + i][LARGURA - 3] = '|';
         }
      

      // sleep(0.001); // Pausa o jogo por 0.1 segundos

      if(posY == 1 ) 
         dirY = 1;
      else if(posY == ALTURA - 2)
         dirY = -1;
      
      if(campo[posY][posX-1] == '|' && posX < LARGURA / 2) { // Raquete do jogador 1
         dirX = 1;
      }   
      else if(campo[posY][posX+1] == '|' && posX > LARGURA / 2) { // Raquete do jogador 2
         
         dirX = -1; 
      }
         
      posAntX = posX;
      posAntY = posY;
      
      posX += dirX;
      posY += dirY;

      if(posX == 0) {
         printf("\nVENCEDOR: JOGADOR 2\n");
         return 0;
      }
      else if(posX == LARGURA - 1) {
         printf("\nVENCEDOR: JOGADOR 1\n");
         return 0;
      }

      campo[posAntY][posAntX] = ' '; // Apaga a bola
      campo[posY][posX] = 'O';       // Desenha a bola na nova posição
   }
}