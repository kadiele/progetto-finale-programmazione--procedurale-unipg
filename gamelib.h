
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// funzione del main
void imposta_gioco();
void gioca();
void termina_gioco();

// enum
enum Tipo_dado{ teschi,scudi_bianchi,scudo_nero};

enum classe_giocatore
{
    barbaro,
    nano,
    elfo,
    mago
};

enum Tipo_zona
{
    corridoio,
    scala,
    sala_banchetto,
    magazzino,
    giardino,
    posto_guardia,
    prigione,
    cucina,
    armedia,
    tempio
};

enum Tipo_tesoro
{ nessun_tesoro,veleno,guarigione,doppia_guarigione
};

enum Tipo_porta
{nessuna_porta, porta_normale, porta_da_scassinare};


// struct
struct Giocatore
{
    char nome_giocatore[20];
    enum classe_giocatore classe;
    struct Zona_segrete *posizione;
    unsigned char p_vita;
    unsigned char dadi_attacco;
    unsigned char N_dadi_defesa;
    unsigned char mente;
    unsigned char potere_speciale;
};

struct Zona_segrete
{
    struct Zona_segrete *Zona_successiva;
    struct Zona_segrete *Zona_precedente;
    enum Tipo_zona zona;
    enum Tipo_tesoro tesoro;
    enum Tipo_porta porta;
};
struct  abitanteSegrete
{
   char nome_abitante[25];
   unsigned char p_vita;
    unsigned char dadi_attacco;
    unsigned char N_dadi_defesa;
};


