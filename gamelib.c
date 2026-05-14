#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include<stdbool.h>
#include "gamelib.h"
#include<time.h>
#define num_zone 15

// le funzione static

static void pulizia();
// funzione del titolo
void titolo();

// puntatore alla lista dei giocatori e abitanti

static struct abitanteSegrete*  abitante = NULL;
static struct Giocatore* giocatore[4]={NULL};

// funzione delle zone della mappa

// funzioni della funzione imposta_gioco

static void genera_mappa();
static void inserisci_zona();
static void cancella_zona();
static void stampa_mappa();
static void chiudi_mappa();
static void riavviare();

// funzione per controllare se  il gioco è impostato
// static void controllo_impostazioni();
//
static const char *Stringclasse(enum classe_giocatore classe);
static const char *Stringzone(enum Tipo_zona zona);
static const char *tesoroToString(enum Tipo_tesoro tesoro);
static const char *porta(enum Tipo_porta porta);
static void elementi(struct Giocatore *giocatore, enum classe_giocatore classe);
// funzione per dellocare la lista dei giocatore
static void dellocalizza();

// funzioni del gioco
static void mappa();
static void avanza();
static void indietreggia();
static void stampa_giocatore();
static void stampa_zona();
static void turni_giocatore();
static void passa(); // per passare il turno ad un altro giocatore
static void appaiare_abitante();
static void vinto();
static void persa();
static void apri_porta();
static void prendi_tesoro();
static void scappa();
static void combatti();
static void gioca_potere_speciale();
static void attaca_abitante();
static void giocatore_rimossa();

//per inizializzare gli elementi dei abittantiSegrete

static void elementi_Abitante();
// puntatori globali
static struct Zona_segrete *pFist = NULL;
static struct Zona_segrete *pLast = NULL;
// variabile globali
static int zona_count = 0;
static  unsigned impostazione = 0; // per verificare se il gioco e stato impostato
static int n_giocatore;
static int turno = 0; // per poter controllare i turni dei giocatori
static int termina_turni;
static int tiro_dado;
bool gioco=false; // per poter controllare se il giocatore ha giocato
bool riavvia=false;
int avanzare=0;
int termina=0;// 
bool abitante_apparve=false;// per controllare se un abitante apparisce o no
static int scappare=0;// per controllare se il giocatore puo scappare o no
// funzione per la pulizia del buffer

static void pulizia()
{
    while (getchar() != '\n' && getchar() != EOF);
}


void titolo()
{
    pulizia();

    /*




     __           _                                 ____                 _
    / _\ ___ __ _| | ___   __ _ _ __   __ _        /___ \_   _  ___  ___| |_
    \ \ / __/ _` | |/ _ \ / _` | '_ \ / _` |_____ //  / / | | |/ _ \/ __| __|
    _\ \ (_| (_| | | (_) | (_| | | | | (_| |_____/ \_/ /| |_| |  __/\__ \ |_
    \__/\___\__,_|_|\___/ \__, |_| |_|\__,_|     \___,_\ \__,_|\___||___/\__|
                          |___/




    return ;

    */
}


// funzione per generare i numeri casuale
static int n_casuale(int min, int max)
{
    return rand() % (max - min + 1) + min;
}
// finzione per liberare la memoria allocata per i giocatori



// funzioni utili per la funzione imposta_gioco()
void imposta_gioco(struct Giocatore* giocatori)
{
    // controllo_impostazione
    time_t t;
    srand((unsigned)time(&t));
    
    int controlla;
    
if (impostazione==1)
{
printf("\t\til gioco e stato impostato, puoi scegliere di rimpostarlo\n\n");
printf("1- premi 1 se vuoi riempostare il giocco\n\n");
scanf("%d",&controlla);
pulizia();
if (controlla==1)
{
    impostazione=0;
    riavviare(giocatore, n_giocatore);
}else{
    if (controlla==2)
    {
        return;
    }
    
}

}
        printf("\t \n\ninserisci un numero di giocatore  tra 1 e 4\t\n\n");
        scanf("%d", &n_giocatore);
        pulizia();
    
        if(n_giocatore <1 || n_giocatore >4  )
        {
        
           
                 pulizia();
            printf("\t hai  inserito un numero sbagliato\n\n\t\t");
            printf("\t\t inserisci di nuovo\n\n");
            scanf("%d",&n_giocatore);
        
        
            
           
        } 
        


    for (int i = 0; i < n_giocatore; i++)
    {
        giocatore[i] = (struct Giocatore *)malloc(sizeof(struct Giocatore));
        if (giocatore[i]== NULL)
        {
            printf("devi scegliere un numero di giocatore mi dispiace!!\n");
        }
        // nome del giocatore
        printf("\t\n\n inserisci il nome del giocatore %d e : \t\n\n", (i + 1));
        scanf("%s", giocatore[i]->nome_giocatore);
        pulizia();
        while (strlen(giocatore[i]->nome_giocatore) > 20)
        {
            
            printf("\t\t\n\nquesto nome è troppo lungo  ,inserishi di nuovo\n\n\n\t");
            scanf("%s", giocatore[i]->nome_giocatore);
            pulizia();
        }
        int risposta;
        do
        {
            printf("devi scegliere la classe del giocatore %d \n :",i+1);
            printf("1- barbaro\n");
             printf("2- nano\n");
             printf("1- elfo\n");
              printf("1- mago\n");
              scanf("%d",&risposta);
              pulizia();
              if (risposta<1|| risposta >4)
              {
                printf("hai sbagliato il numero , deve essere compreso tra 1 e 4\n");
                printf("inserisci di nuovo\n");
                scanf("%d",&risposta);
              }
              elementi(giocatore[i], risposta);
        } while (risposta<1|| risposta >4);
          
        // punti da sacrificare o aumentare
        int scelta;
        do
        {

            printf("\t\n puoi scelgliere di sacrificare un punto mente aumentando une punto vita\t\t\n");
            printf("\t\n premi 1: se vuoi sacrificare un punto mente e aumentare il punto vita\n");
            printf("\t\npremi 2 se vuoi sacrificare un punto  vita aumentando il punto mente\n");
            scanf("%d", &scelta);
            if (scelta == 1)
            {
                giocatore[i]->mente -= 1;
                giocatore[i]->p_vita += 1;
            }
            else if (scelta == 2)
            {

                giocatore[i]->mente += 1;
                giocatore[i]->p_vita -= 1;
            }else if (scelta <0|| scelta >2)
            {
                printf("hai inserito un numero sbagliato!!\n");
            }
            

        } while ( scelta <1 || scelta >2);
    }
    void mappa();
    impostazione=1;
    printf("\n il gioco e impostato\n");
    if (impostazione==1 && riavvia==true)
    {
        gioca(giocatori);
     
    }
    
    return;
}





// funzione per deallocare la lista dei giocatore

// inserimento classe
static const char *Stringclasse(enum classe_giocatore classe)
{

    printf("1- barbaro\n\n");
    printf("2-nano\n\n");
    printf("3-elfo\n\n");
    printf("4-mago\n\n");
    switch (classe)
    {
    case 1:
        return "barbaro";
        break;
    case 2:
        return "nano";
        break;
    case 3:
        return "elfo";
        break;
    case 4:
        return "mago";
    default:
        "il numero di classe inserito e sbagliato";
        break;
    }
}




// inserimento tipo_zona
static const char *Stringzone(enum Tipo_zona zona)
{
    switch (zona)
    {
    case corridoio:
        return "corridoio";
        break;

    case scala:
        return "scala";
        break;

    case sala_banchetto:
        return "sala_banchetto";
        break;

    case magazzino:
        return "magazzino";
        break;

    case giardino:
        return "giardino";
        break;

    case posto_guardia:
        return "posto_guardia";
        break;

    case prigione:
        return "prigione";
        break;

    case cucina:
        return "cucina";
        break;

    case armedia:
        return "armedia";
        break;

    case tempio:
        return "tempio";
        break;

    default:
        return "errore\n\n";
        break;
    }
}



// inserimento tipo_tesoro
static const char *tesoroToString(enum Tipo_tesoro tesoro)
{
    switch (tesoro)
    {
    case nessun_tesoro:
        return "nessun_tesoro";
        break;

    case veleno:
        return "veleno";
        break;

    case guarigione:
        return "guarigione";
        break;

    case doppia_guarigione:
        return "doppia_guarigione";
        break;

    default:
        return "errore\n";
        break;
    }
}



// inserimento tipo_porta

static const char *porta(enum Tipo_porta porta)
{
    switch (porta)
    {
    case nessuna_porta:
        return "nessuna:porta";
        break;

    case porta_normale:
        return "porta_normale";
        break;

    case porta_da_scassinare:
        return "porta_da_scassinare";
        break;

    default:
        return "errore";
        break;
    }
}


// valori iniziale degli elemti della classe
static void elementi(struct Giocatore *giocatore, enum classe_giocatore classe)
{
                    giocatore->classe = classe;
                    printf("\t1- barbaro\n\n");
                    printf("\t2- nano\n\n ");
                    printf("\t3- elfo\n\n");
                    printf("\t4- mago\n\n");
                    switch (classe)
    {
        case 1:
                        giocatore->dadi_attacco = 3;
                        giocatore->N_dadi_defesa = 2;
                        giocatore->p_vita = 8;
                        giocatore->mente = n_casuale(1, 2);
                        giocatore->potere_speciale = 0;
                        break;
        case 2:
                        giocatore->dadi_attacco = 2;
                        giocatore->N_dadi_defesa = 2;
                        giocatore->p_vita = 7;
                        giocatore->mente = n_casuale(2, 3);
                        giocatore->potere_speciale = 1;
                        break;
        case 3:
                        giocatore->dadi_attacco = 2;
                        giocatore->N_dadi_defesa = 2;
                        giocatore->p_vita = 6;
                        giocatore->mente = n_casuale(3, 4);
                        giocatore->potere_speciale = 1;
                        break;
        case 4:
                        giocatore->dadi_attacco = 1;
                        giocatore->N_dadi_defesa = 2;
                        giocatore->p_vita = 4;
                        giocatore->mente = n_casuale(4, 5);
                        giocatore->potere_speciale = 3;
                        break;
        default:
                        printf("non ci sono dei valori");
                        break;
        }
    }



    // funzione della mappa
    void mappa()
    {
        int scelta;
        do
        {
            printf("\n\nm\t\t menù della mappa del gioco\n\n");
            printf("fa una scelta\n\n");
            printf("1- genera_mappa\n\n");
            printf("2- inserisci_zona\n\n");
            printf("3- stampa_mappa\n\n");
            printf("4- cancella_zona \n\n");
            printf("5 chiudi_mappa\n\n");
            scanf("%d", &scelta);
            pulizia();
            switch (scelta)
            {
            case 1:
                genera_mappa();
                break;
            case 2:
                inserisci_zona();
                break;
            case 3:
                stampa_mappa();
                break;
            case 4:
                cancella_zona();
                break;
            case 5:
                chiudi_mappa();
            break;
        default:
            printf(" \t hai fatto un errore d'nserimento\n\n");
            break;
        }

    } while (scelta != 5);
    pulizia();
    return;
}




// funzione per creare la mappa
void genera_mappa()
{
    srand(time(NULL));
    for (int i = 0; i < 15; i++)
    {
        struct Zona_segrete *pNew = (struct Zona_segrete *)malloc(sizeof(struct Zona_segrete));
        if (pNew == NULL)
        {
            printf("mappa vuota");
        }
        
        // assegno i valori in modo casuale ai campi della zona segreta
        printf("zona%d\n\n", i + 1);
        pNew->zona = rand() % 10;
        pNew->porta = rand() % 33;
        // decido di mettere una probabilita da 0 a 19 per tesoro
        pNew->tesoro = rand() % 20;

        // collega la zona dentro la lista
        pNew->Zona_precedente = pLast;
        pNew->Zona_successiva = NULL;

        if (pNew == pFist)
        {
            pNew->Zona_precedente = NULL;
        }
        if (pLast != NULL) // cioe la lista non è vuota
        {
            // qua inserisco la nuova zona alla fine della lista
            pLast->Zona_successiva = pNew;
        }
        else
        {
            pFist = pNew;
        }
        pLast = pNew;
    }
    pulizia();
    // decido di aggiudere 15 zone di piu
    zona_count += 15;
}



// funzione inserisci_zona
void inserisci_zona(int posizione)
{
    pulizia();
    // per allocare nuna nuova zona
    struct Zona_segrete *pNew = (struct Zona_segrete *)malloc(sizeof(struct Zona_segrete));
    printf("\t\tscegli una posizione ");
    scanf("%d", &posizione);

    while (getchar() != '\n')
        ;
    pNew->zona = rand() % 10;
    pNew->porta = rand() % 33;
    // decido di mettere una probabilita da 0 a 19 per tesoro
    pNew->tesoro = rand() % 20;
    if (posizione > zona_count)
    {
        printf("la posizione inserita e fuori zona");
        printf("inserisci di nuovo\n");
        scanf("%d", &posizione);
        
    }else if (posizione<=1)
        {
            pNew->Zona_precedente==NULL;
            pNew->Zona_successiva=pFist;
            if (pFist!=NULL)
            {
                pFist->Zona_precedente=pNew;
            }
            pFist=pNew;
            if (pLast==NULL)
            {
                pLast=pNew;
            }
            
        }else if (pFist == NULL)
    {
        pFist = pNew;
        pLast = pNew;
    }
    else
    {
        struct Zona_segrete *pScan = pFist;
        for (int i = 0; i < posizione - 1 && pScan != NULL; i++)
        {
            pScan = pScan->Zona_successiva;
        }
        // adesso inserisco il nuovo valore in posizione i
        pNew->Zona_precedente = pScan;
        pNew->Zona_successiva = pScan->Zona_successiva;
        if (pScan->Zona_successiva != NULL)
        {
            pScan->Zona_successiva->Zona_precedente = pNew;
        }
        pScan = pScan->Zona_successiva = pNew;
    }
    zona_count++;
}



// funzione cancella zona
void cancella_zona(int posizione)
{
    pulizia();
    struct Zona_segrete *temp = pFist;
    if (pFist == NULL)
    {
        printf("questa lista e vuota");
    }
    else
    {
        printf("scegli una posizione in cui vuoi cancellare una zona");
        scanf("%d", &posizione);
        if (posizione > zona_count)
        {
            printf("posizione inesistente , scegli di nuovo");
            scanf("%d", &posizione);
        }
        for (int i = 0; i < posizione && temp != NULL; i++)
        {

            temp = temp->Zona_successiva;
        }
        if (temp == NULL)
        {
            printf("lista vuota, posizione inesistente !!!");
            return;
        }
        if (temp->Zona_precedente != NULL)
        {
            temp->Zona_precedente->Zona_successiva = temp->Zona_precedente;
        }
        else
        {

            // se voglio cacellare un elemento l'ultimo elemento
            pLast = temp->Zona_precedente;
        }

        free(temp);
    }
    zona_count--;
}



// funzione stampa mappa
void stampa_mappa()
{
    pulizia();
    struct Zona_segrete *temp = pFist;
    int i = 1;

    do
    {
        printf("zona %d=%s\n\n", i, Stringzone(temp->zona));
        i++;
        temp = temp->Zona_successiva;
    } while (temp != NULL);
    return;
}




void chiudi_mappa()
{
    if (impostazione == 0)
    {
        impostazione = 1;
        return;
    }
    else
    {
        printf("la mappa e già creata");
    }
}




// funzione per poter fare i turni
void turni_giocatore()
{
    while (termina_turni == 0)
    {
        if (n_giocatore == 1)
        {
            turno = 0;
        }
        else
        {
            turno = rand() % (n_giocatore - 1) + 1;
        }
        for (int i = 1; i < n_giocatore; i++)
        {
            if (turno == n_giocatore)
            {
                turno = 0;
            }
            while (giocatore[turno]->p_vita == 0)
            {
                turno++;
                if (turno == n_giocatore)
                {
                    turno = 0;
                }
            }
            int scelta=0;
              while (scelta==0){
                printf("adesso devi scegliere una funzionalità \n\n tra 1 e 10");
                printf("\t\n1-anvaza ");
                printf("\t\n 2- indietreggia ");
                printf("\t\n 3-stampa giocatore ");
                printf("\t\n 4- stampa_zona");
                printf("\t\n 5- apri_porta ");
                printf("\t\n 6- prendi_tesoro ");
                printf("\t\n 7- scappa");
                printf("\t\n 8- combatti");
                printf("\t\n 9- gioca_potere_speciale ");
                printf("\t\n 10- passa\n");
                scanf("%d", &scelta);
                switch (scelta)
                {
                case 1:
                            avanza(giocatore[turno]);
                            break;
                case 2:
                            indietreggia(giocatore[turno]);
                            break;
                case 3:
                            stampa_giocatore(giocatore[turno]);
                            break;
                case 4:
                            stampa_zona(giocatore[turno]);
                            break;
                case 5:
                            apri_porta(giocatore[turno]);
                            break;
                case 6:
                            prendi_tesoro(giocatore[turno]);
                            break;
                case 7:
                            scappa(giocatore[turno]);
                            break;
                case 8:
                            combatti(giocatore[turno]);
                            break;
                case 9:
                            gioca_potere_speciale(giocatore[turno]);
                            break;
                case 10:
                            passa(giocatore[turno]);
                            break;

                default:
                            printf("hai fatto un errore d'inserimento");
                            break;
                }
            }
        }
        if (giocatore[turno]->posizione == pLast)
        {
            vinto();
            printf("\n\t complimenti hai vinto il gioco ");
            termina_gioco();
            return;
        }
    }
}



 // funzione per inizializzare di valori degli abitanti segrete

 void elementi_Abitante(struct  abitanteSegrete* abitanti){

abitanti ->dadi_attacco=n_casuale(1,6);
abitanti->N_dadi_defesa =n_casuale(3,5);
abitanti ->p_vita =n_casuale(1,4);

snprintf(abitanti->nome_abitante , sizeof(abitanti->nome_abitante), "abitante%d", rand()%50);
printf("\n\nil nome %s",abitanti->nome_abitante);
printf("\n\ndadi_difesa %d", abitanti  ->N_dadi_defesa);
printf("\n\n dado_attaco  %d", abitanti ->dadi_attacco);
printf("\n\n punto vita %d", abitanti ->p_vita);
return;
 }



//funzione per aprire la porta

void apri_porta(struct  abitanteSegrete* abitante ){

pulizia();
if (giocatore[turno] -> posizione-> porta ==nessuna_porta)
{
   printf("non c'e una pora\n\n");
   return;
}else if (giocatore[turno] -> posizione -> porta== porta_normale)
{
    printf("hai aperto la porta normale\n\n");
}else if (giocatore[turno]-> posizione -> porta==porta_da_scassinare)
{
    int tiro_dado= rand()%6;
    if (tiro_dado <= giocatore[turno] ->mente)
    {
        printf("complimenti!! la porta e scassinata ,adesso puoi avanzare nella zona successiva\n\n");
        giocatore[turno] -> posizione -> porta=1;
        return;
    }else{

        int random = rand()%100;
        if (random <=10)
        {
            printf("devi ritornare sullla prima  zona, mi dispiace\n\n");
            giocatore[turno]-> posizione =pFist;
        }else if (random<=50 && random>=40)
        {
            printf("mi dispiace hai perso un punto vita\n\n");
            giocatore[turno]-> p_vita--;
        }
        else{

            if (random<=40 % random >=10)
            {
               appaiare_abitante(abitante);
            }else{
                printf("devi perdere un punto vita ");
                giocatore[turno]->p_vita--;
            }
            
        }
        
    }
    
}

return;

}




//funzione per predere il tesoro

void prendi_tesoro(){
pulizia();
if (giocatore[turno]->posizione-> tesoro==nessun_tesoro)
{
    printf("\n\n dove sei c'e nessu tesoro, mi dispiace\n\n");
}else if (giocatore[turno]->posizione->tesoro==veleno)
{
   printf("\n\nmi dispiace hai perso due punti vita\n");
   giocatore[turno]->p_vita-=2;
}else if (giocatore[turno]->posizione->tesoro==guarigione)
{
    printf("\n\nhai guadagnato un punto vita\n\n");

    giocatore[turno]->p_vita+=1;


}else if (giocatore[turno]->posizione->tesoro==doppia_guarigione)
{
    printf("\n\n hai guadagnato due punto vita\n\n");
    giocatore[turno]->p_vita+=2;
}
return;
}



//funzione per poter scappare
void scappa(struct Giocatore* giocatori,struct abitanteSegrete* abitante ){
pulizia();
time_t t;
srand((unsigned)time(&t));
//in giocatore lancia un dado

if (scappare==1)
{
    printf("\n ouoi avanzare\n");
}else{

   int dado=n_casuale(1,6);
printf("hai lanciato un dado e il risultato e :%d\n", dado);
if (dado<= giocatori->mente)
{
    
printf("adesso hai indietreggiato in zona precedente \n");
indietreggia(giocatori);

}else{

    elementi_Abitante(abitante);
    giocatori->N_dadi_defesa /=2;
    attaca_abitante(giocatori, abitante);

}
}

return turni_giocatore();
}

// funzione per poter rimovere un giocatore 
void giocatore_rimossa(int rimovere){

for (int i = 0; i < rimovere-1; i++)
{
    giocatore[turno]=giocatore[i+1];
}
(rimovere)--;
n_giocatore--;
printf("rimaste solo %d giocatori\n", n_giocatore);
}


enum Tipo_dado risultato_attaco_difesa(){
int risolvere=rand()%6;
if (risolvere<=2)
{
    return teschi;
}else  if (risolvere >2 && risolvere<=4) 
{
    return  scudi_bianchi;
}else{
    return scudo_nero;
}

}
//funzione per poter  combattere
 void combatti(struct Giocatore* giocatori, struct abitanteSegrete* abitanti){
time_t t;
srand((unsigned)time(&t));
pulizia();
int giocatore_dado=0;
int abitante_dado=0;
elementi_Abitante(abitanti);
printf("%s  lancia %d dado e %s lancia %d dado per determinare chi inizia \n\n", giocatore[turno]->nome_giocatore, giocatore_dado, abitanti->nome_abitante, abitante_dado);
 
while (abitanti->p_vita >0 && giocatori ->p_vita >0)
{
    giocatore_dado=rand()%6;
    abitante_dado=rand()%6;
    int attaco_success=0;
    int registrato=0;
   enum Tipo_dado risultati=  risultato_attaco_difesa();
    if (giocatore_dado>= abitante_dado)
    {
        printf("il giocatore %s inizia a combattere \n\n", giocatori->nome_giocatore);
        for (int  i = 0; i < giocatori->dadi_attacco; i++)
        {
           if (risultati==teschi)
        {
            attaco_success++;
        } 
        }
        
        for (int  i = 0; i < abitanti->dadi_attacco; i++)
        {
            if (risultati==scudo_nero)
            {
                registrato++;
            }
            
        }
        if ((attaco_success-registrato)>0)
        {
            if (abitanti->p_vita <(attaco_success-registrato))
            {
                abitanti->p_vita=0;
            }else{
                abitanti->p_vita-=attaco_success-registrato;
            }
            
        }
        attaco_success=0;
        registrato=0;
        for (int i = 0; i < abitanti->dadi_attacco; i++)
        {
            if (risultati==teschi)
            {
                attaco_success++;
            }
            
        }
        
        for (int i = 0; i < giocatori->N_dadi_defesa; i++)
        {
            if (risultati==scudi_bianchi)
            {
                registrato++;
            }
            
        }
        if ((attaco_success-registrato)>0)
        {
            if (giocatori->p_vita< (attaco_success-registrato))
            {
                giocatori->p_vita=0;
            }else{
                giocatori->p_vita-=attaco_success-registrato;
            }
            
        }
       // int attaco_success=0;
        //int registrato=0;
        for (int  i = 0; i < giocatori->N_dadi_defesa; i++)
        {
            if (risultati==scudo_nero)
            {
                registrato++;
            }
            
        }
        if ((attaco_success-registrato)>0)
        {
            if (giocatori->p_vita<(attaco_success-registrato))
            {
                giocatori->p_vita=0;
            }else{
                giocatori->p_vita-=attaco_success-registrato;
            }
            
        }
       // int registrato=0;
        //int attaco_success=0;
        
         for (int  i = 0; i < giocatori->dadi_attacco; i++)
        {
            if (risultati==teschi)
            {
                attaco_success++;
            }
            
        }
        for (int  i = 0; i < abitanti->N_dadi_defesa; i++)
        {
            if (risultati== scudo_nero)
            {
                registrato++;
            }
            
        }
        
        if ((attaco_success-registrato)>0)
        {
            if (abitanti->p_vita<(attaco_success-registrato))
            {
                abitanti->p_vita=0;
            }else{
                abitanti->p_vita-=attaco_success-registrato;
            }
            
        }
    }
    
}
if (giocatore[turno]->p_vita<=0)
{
    if (n_giocatore==1)

        printf("%s e l'ultimo giocatore\n\n", giocatore[turno]->nome_giocatore);
        termina_gioco();
        return ;
        
    }
    if (abitante -> p_vita<=0)
    {
        
        return turni_giocatore();
    }
    
    pulizia();
    return;
}



 




 

// funzione gioca potere speciale

 void gioca_potere_speciale(struct Giocatore* giocatori){
time_t t;
srand((unsigned)time(&t));
pulizia();
if (abitante_apparve==false)
{
    printf("\n mi dispiace non puoi usare il tuo potere speciale , perchè non c'e un abitante qua\n");
}else{

    if (giocatore[turno]->potere_speciale>0)
    {
        printf("complimenti!! l'abitante e stato ucciso\n\n");
        giocatore[turno]->potere_speciale--;
    }else{

        printf("\n mi dispiace !! non hai un potere speciale per uccidere un abitante");
        printf("\n devi per forza appaiare un abitante\n");
        appaiare_abitante(abitante);
    }
    
}
return turni_giocatore();

 }

 //funzione gioca 

void gioca(struct Giocatore* giocatori)
{
    
    for(int i=0;i<n_giocatore;i++)
    {
       giocatore[i]-> posizione=pFist;
    }
    gioco=true;
    if (impostazione==0)
    {
        printf("\t\n scusa ma devi impostare il gioco prima di poter giocare\n\n");
        return imposta_gioco(giocatori);

    }else if (zona_count< num_zone)
    {
        printf("il gioco non si puoi iniziare con meno di 15 zone, devi  inserire altre zone");
        return mappa();
    }else if (pFist==NULL|| pLast==NULL)
    {
        printf("\t\t il gioco non e stato impostato\n\n");
        return;
    }
    
    if (impostazione==1)
    {
       turni_giocatore();
       termina_gioco();;       
        
    }
    
    
       
    
    
}




void termina_gioco()
{
if (gioco==true)
{
    printf("\t\n\n vi ringrazio di aver partecipato al gioco!!");
    printf("\t\n\nadesso potete scegliere di giocare di nuovo o no\n\n");
    int scelta;
    do
    {
       printf("\n\nfa una scelta tra 1 e 2\n\n");
       printf("\t\n premi 1  se vuoi giocare di nuovo");
       printf(" \n\t premi 2 se non vuoi giocare di nuova");
       scanf("%d",&scelta);
    } while (scelta!= 1 && scelta !=2);
    if (scelta==1)
    {
    riavviare() ;
    }else
    return;
    for (int  i = 0; i < n_giocatore; i++)
    {
        free(giocatore[i]);
        return;
    }
    
}



}

//funzione stampa giocatore

void stampa_giocatore(struct Giocatore* giocatori){
pulizia();
printf("\n\n iil nome del giocatore e:%s", giocatore[turno]-> nome_giocatore);
printf("\n\n punto di vita: %d", giocatore[turno]->p_vita);
printf("\n\n  mente :%d", giocatore[turno]->mente);
printf("\n\n dadi  defesi :%d", giocatore[turno]->N_dadi_defesa);
printf("\n\npotere speciale:%d", giocatore[turno]->potere_speciale);
printf("\n\n dadi attacco :%d", giocatore[turno]-> dadi_attacco);
printf("\n\n classe del giocatore: %s", Stringclasse(giocatore[turno]->classe));
printf("\n\n");
}





//funzione per poter avanzare
void avanza(struct Giocatore* giocatori){
    __time_t t;
    srand((unsigned)time(&t));
if (giocatore[turno]->posizione->porta=nessuna_porta)
{
   printf("\n\nnon si puo ananzare mi dispiace !!\n");
   avanzare=0;
   return;

}else{
    apri_porta(abitante);
    giocatore[turno]->posizione=giocatore[turno]->posizione->Zona_successiva;
    if (giocatore[turno]->posizione->Zona_successiva==pLast)
    {
       vinto();
       termina=1;
       termina_gioco();
    }else{
        printf("adesso sei in zona:%s\n\n", Stringzone((giocatore[turno]->posizione)->zona));
        struct abitanteSegrete* abitante;
        int probabilita=rand()%3;
        if (probabilita==0 || giocatore[turno]->posizione ==pLast)
        {
            appaiare_abitante(abitante);
        }else{
            printf("\n\nnon c'e un abitante qua \n");
            return;
        }
        
    }
    
}
pulizia();

}

//



// funzione per poter indietreggiare

void indietreggia(struct Giocatore* giocatori, struct abitanteSegrete* abitante){
pulizia();
if (scappare ==1)
{
   printf(" puoi indietreggiare nella zona precedente\n");


}
if (giocatore[turno]->posizione->Zona_precedente!=NULL)
{
  giocatore[turno]->posizione= giocatore[turno]->posizione->Zona_precedente;

int proba_appaiare=rand()%3;
if (scappare==1)
{
    proba_appaiare=0;
}
if (proba_appaiare==0)
{
    appaiare_abitante(abitante);
}else{

    printf("non c'e un abittante a appaiare \n");
}

}else{

    printf("non c'è una zona precedente \n");
}
pulizia();
return;
}

//funzione per stampare la zona 

void stampa_zona(struct Zona_segrete* segrete ){

pulizia();
printf(" prima zona : %s\n",Stringzone(giocatore[turno]->posizione->zona));
printf(" porta; %s\n", porta(giocatore[turno]->posizione->porta));
printf("tesoro :%s\n",tesoroToString(giocatore[turno]->posizione->tesoro));
printf("prossima zona :%s\n",Stringzone((giocatore[turno]->posizione->Zona_successiva)->zona));
if (giocatore[turno]->posizione->Zona_precedente==NULL)
{
    printf("zona precedente :%s\n", Stringzone((giocatore[turno]->posizione->Zona_precedente)->zona));
    printf(" hai indietreggiato in zona:%s\n",Stringzone((giocatore[turno]->posizione)->zona));
    }

}


//funzione per poter passare o no
void passa(struct Giocatore* giocatori){
pulizia();
if (avanzare==1)
{
   printf("avevi gia avanzato\n");
   avanzare=0;
}else{

    printf("il giocatore %s ha deciso di passare il turno \n", giocatore[turno]->nome_giocatore);
}
return;
}


//per  appaiare un abitante

void appaiare_abitante(){

scappare=1;
printf("\n attenzione !! c'è un abittante qua \n");
int scelta;
do
{
   
 printf("\n adesso puoi scegliere  di combattere l'abitante o giocare il potere speciale per poter ucciderlo\n");
printf("\n fa una scelta tra 1, 2 e 3\n");
printf("1- scappa \n\n");
printf("2- gioca il potere speciale \n");
printf("3- combatti\n");
printf("\n ");

scanf("%d",&scelta);
pulizia();
if (scelta<1 || scelta >3)
{
    printf("\n inserimento sbagliato \n\n ");

    printf("inserisci di nuovo \n");
    scanf("%d", &scelta);
switch (scelta)
{
    case 1:
    scappa(giocatore[turno], abitante );
    break;

case 2:
    gioca_potere_speciale(giocatore[turno]);
    break;


default:    
    printf("errore d'inserimento\n");
    break;
}

}
} while (scelta<1 || scelta >3);

}

//

void attaca_abitante( struct Giocatore* giocatori, struct abitanteSegrete* abitante){
pulizia();
while (abitante->p_vita>0  && giocatori->p_vita>0)
{
   
    enum Tipo_dado risultato=  risultato_attaco_difesa();
     int attacco_success=0, registrato=0;
    for (int  i = 0; i < abitante->dadi_attacco; i++)
    {
        if (risultato== teschi)
        {
            attacco_success++;
        }
        
    }
    if ((attacco_success-registrato) >0)
    {
        if (giocatori->p_vita < (attacco_success-registrato))
        {
            giocatori->p_vita=0;
        }else{

            giocatori->p_vita -=attacco_success-registrato;
        }
        
    }
    attacco_success=0;
    registrato=0;
    for (int i = 0; i < giocatori->dadi_attacco; i++)
    {
        if (risultato==teschi)
        {
            attacco_success++;
        }
        
   
    }
    for (int i = 0; i < abitante->N_dadi_defesa; i++)
    {
        if (risultato==scudo_nero)
        {
            registrato++;
        }
        
    }
    
    if ((attacco_success-registrato)>0)
    {
        if (abitante ->p_vita < (attacco_success-registrato))
        {
            abitante -> p_vita=0;
        }else{

            abitante ->p_vita-=attacco_success-registrato;
        }
        
    }
    
    
}

// se un  abitante non ha piu di punto vito lo rimosso del gioco
if (giocatori->p_vita <=0)
{
    if (n_giocatore==1)
    {
        printf(" %s mi dispiace ma  ti rimosso dal gioco \n", giocatore[turno]->nome_giocatore);
        termina_gioco();
    }else{
        printf(" %s mi dispiace sei morto \n", giocatore[turno]->nome_giocatore);
        giocatore_rimossa(n_giocatore);
    }
    
}
if (abitante ->p_vita<=0)
{
    printf("%s sei rimosso dal gioco \n ",abitante->nome_abitante);
}

return turni_giocatore();

}
///


//funzione vinto
void vinto(){
printf("\n complimenti!!  hai vinto la partita \n");

/*
                                            $$\ $$\                                     $$\     $$\ $$\ $$\       $$\                 $$\                  $$\             $$\                     
                                            $$ |\__|                                    $$ |    \__|$$ |$$ |      $$ |                \__|                 \__|            $$ |                    
 $$$$$$$\  $$$$$$\  $$$$$$\$$$$\   $$$$$$\  $$ |$$\ $$$$$$\$$$$\   $$$$$$\  $$$$$$$\  $$$$$$\   $$\ $$ |$$ |      $$$$$$$\   $$$$$$\  $$\       $$\    $$\ $$\ $$$$$$$\  $$$$$$\    $$$$$$\        
$$  _____|$$  __$$\ $$  _$$  _$$\ $$  __$$\ $$ |$$ |$$  _$$  _$$\ $$  __$$\ $$  __$$\ \_$$  _|  $$ |$$ |$$ |      $$  __$$\  \____$$\ $$ |      \$$\  $$  |$$ |$$  __$$\ \_$$  _|  $$  __$$\       
$$ /      $$ /  $$ |$$ / $$ / $$ |$$ /  $$ |$$ |$$ |$$ / $$ / $$ |$$$$$$$$ |$$ |  $$ |  $$ |    $$ |\__|\__|      $$ |  $$ | $$$$$$$ |$$ |       \$$\$$  / $$ |$$ |  $$ |  $$ |    $$ /  $$ |      
$$ |      $$ |  $$ |$$ | $$ | $$ |$$ |  $$ |$$ |$$ |$$ | $$ | $$ |$$   ____|$$ |  $$ |  $$ |$$\ $$ |              $$ |  $$ |$$  __$$ |$$ |        \$$$  /  $$ |$$ |  $$ |  $$ |$$\ $$ |  $$ |      
\$$$$$$$\ \$$$$$$  |$$ | $$ | $$ |$$$$$$$  |$$ |$$ |$$ | $$ | $$ |\$$$$$$$\ $$ |  $$ |  \$$$$  |$$ |$$\ $$\       $$ |  $$ |\$$$$$$$ |$$ |         \$  /   $$ |$$ |  $$ |  \$$$$  |\$$$$$$  |      
 \_______| \______/ \__| \__| \__|$$  ____/ \__|\__|\__| \__| \__| \_______|\__|  \__|   \____/ \__|\__|\__|      \__|  \__| \_______|\__|          \_/    \__|\__|  \__|   \____/  \______/       
                                  $$ |                                                                                                                                                             
                                  $$ |                                                                                                                                                             
                                  \__|                                                                                                                                                             
*/
return;

}

void perso(){
    printf("\n mi dispiace !! hai perso la partita\n");
    printf("\n comunque puoi giocare di nuovo\n");
    /*


 _             _                                  _  _ 
| |           (_)                                | || |
| |__    __ _  _   _ __    ___  _ __  ___   ___  | || |
| '_ \  / _` || | | '_ \  / _ \| '__|/ __| / _ \ | || |
| | | || (_| || | | |_) ||  __/| |   \__ \| (_) ||_||_|
|_| |_| \__,_||_| | .__/  \___||_|   |___/ \___/ (_)(_)
                  | |                                  
                  |_|                                  


    
    */
   return ;
}

//funzione per dellocallizzare riavviare l'impostazione

void riavviare(struct Giocatore* giocatori, int n_giocatore){

pulizia();
riavvia=true;
for (int  i = 0; i < n_giocatore; i++)
{
    free(giocatore[i]);
}
struct Zona_segrete* tmp;
while (tmp!=NULL)
{
    tmp=pFist->Zona_successiva;
    free(pFist);
    pFist=tmp;
}
struct Zona_segrete* tmp1;
while (tmp1!=NULL)
{
    tmp1=pLast->Zona_precedente;
    free(pLast);
    pLast=tmp1;

}
pFist=NULL;
pLast=NULL;
tmp=NULL;
impostazione=0;
avanzare =0;
termina=0;
gioco=false;
return imposta_gioco(giocatori);

}
