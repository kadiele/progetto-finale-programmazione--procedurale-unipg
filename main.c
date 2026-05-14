#include <stdio.h>
#include <stdlib.h>
#include "gamelib.h"
#include<time.h>

int main(void ){
    unsigned int scelta;
    printf("benvenuto a SCALOGNA-QUEST !!\n\n");
    printf("fa una scelta tra : 1,2,3\n\n");
    printf("1- imposta gioco\n\n");
    printf("2- gioca \n\n");
    printf("3- termina gioco1n1n");
    scanf("%d", &scelta);
    do
    {
        switch (scelta)
        {
        case 1:
        imposta_gioco();
            break;
        case 2: 
            gioca();
        break;
        case 3:
            termina_gioco();
            break;
        default:
        printf("errore d'inserimento\n\n");
            break;
        }
    } while (scelta!=3);
    
}