#ifndef DATA_ACCESS_H
#define DATA_ACCESS_H

#include <libpq-fe.h>
#include <string.h>
#include <stdio.h>
#include <gtk/gtk.h>

typedef struct
{
    char *movimento;
    char *item;
    char *codigo;
    char *nome;
    char *descricao;
    char *quantidade;
    char *un;
    char *data;
    char *obs;
    char *tipo;
}Movimento;

typedef struct 
{
    char *iditem;
    char *codigo;
    char *nome;
    char *descricao;
    char *quantidade;
    char *un;
    char *classe;
    char *deleted;
}Item;

static PGconn *connect();

GListStore *GetItens();
GListStore *GetItem(const char *codigo);

GListStore *GetClasses();
GListStore *GetItemClasse(char *idclasse);

GListStore *GetMovimento(char *dataini, char *datafin, const char *codigo);

char* InsertNovaClasse(GtkStringList *list);
char *InsertNovoItem(GtkStringList *list);
static void InsertMovimento(GtkStringList *list);
char *UpdateItem(GtkStringList *list);
char *DeleteItem(const char *iditem);

char *EntradaEstoque(const char *iditem, char *quantidade);
char *SaidaEstoque(const char *iditem, char *quantidade);

#endif
