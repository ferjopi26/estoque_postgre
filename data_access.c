#include "data_access.h"
#include "message_dialog.h"

static PGconn *connect()
{
    char *conninfo = "dbname=estoque user=fernando password=ferjopi26 host=localhost port=5432";

    PGconn *conn = PQconnectdb(conninfo);
    
    if (PQstatus(conn) != CONNECTION_OK) {
        printf("Error while connecting to the database server: %s\n", PQerrorMessage(conn));

        PQfinish(conn);

        return NULL;
    }
    else return conn;
}

/*****************************************************************************************************************************************************/

/******************************** itens **************************************************************************************************************/
GListStore *GetItens()
{
    //GListStore *store = g_list_store_new(G_TYPE_OBJECT);
    GListStore *store = g_list_store_new(GTK_TYPE_STRING_LIST);
    GtkStringList *list;
    PGresult *result;
    
    char *sql = "SELECT itens.iditem, itens.codigo, itens.nome, itens.descricao, itens.quantidade, itens.un, classes.classe, itens.classe AS idclasse FROM itens \
    INNER JOIN classes ON itens.classe = classes.idclasse WHERE itens.deleted = 0 ORDER BY itens.nome";

    PGconn *conn = connect();

    result = PQexec(conn, sql);

    PQfinish(conn);

    int rows = PQntuples(result);
    
    for (int i = 0; i < rows; i++)
    {
        char *array[] = {PQgetvalue(result, i, 0), PQgetvalue(result, i, 1), PQgetvalue(result, i, 2), PQgetvalue(result, i, 3), PQgetvalue(result, i, 4), 
        PQgetvalue(result, i, 5), PQgetvalue(result, i, 6), PQgetvalue(result, i, 7), NULL};
        list = gtk_string_list_new ((const char* const*) array);
        g_list_store_append(store, list);
    }
    
    PQclear(result);

    return store;
}

GListStore *GetItem(const char *codigo)
{
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);
    GtkStringList *list;
    char sql[1000];
    
    sprintf(sql, "SELECT itens.iditem, itens.codigo, itens.nome, itens.descricao, itens.quantidade, itens.un, classes.classe FROM itens INNER JOIN classes \
    ON itens.classe = classes.idclasse WHERE itens.deleted = 0 AND itens.codigo LIKE $1 ORDER BY itens.nome");
    
    PGconn *conn = connect();
    PGresult *result;

    const char *paramValues[1];
    char like_pattern[100];
    snprintf(like_pattern, sizeof(like_pattern), "%%%s%%", codigo);
    
    paramValues[0] = like_pattern;

    result = PQexecParams(
        conn,
        sql,
        1,         // Number of parameters
        NULL,      // Parameter types (NULL infers types)
        paramValues,
        NULL,      // Parameter lengths (NULL for null-terminated strings)
        NULL,      // Parameter formats (NULL for text format)
        0          // Result format (0 for text format)
    );

    int rows = PQntuples(result);
    
    for (int i = 0; i < rows; i++)
    {
        char *array[] = {PQgetvalue(result, i, 0), PQgetvalue(result, i, 1), PQgetvalue(result, i, 2), PQgetvalue(result, i, 3), PQgetvalue(result, i, 4), 
        PQgetvalue(result, i, 5), PQgetvalue(result, i, 6), NULL};
        list = gtk_string_list_new ((const char* const*) array);
        g_list_store_append(store, list);
    }
    PQclear(result);
    
    return store;
}

char *InsertNovoItem(GtkStringList *list)
{
    const char *codigo = gtk_string_list_get_string(list, 0);
    const char *nome = gtk_string_list_get_string(list, 1);
    const char *descricao = gtk_string_list_get_string(list, 2);
    const char *un = gtk_string_list_get_string(list, 3);
    const char *classe = gtk_string_list_get_string(list, 4);

    int last_insert_id = -1;
    char *message;
    
    PGconn *conn = connect();
    PGresult *result;

    const char *param_codigo = codigo;
    const char *param_nome = nome;
    const char *param_descricao = descricao;
    const char *param_quantidade = "0";
    const char *param_un = un;
    const char *param_classe = classe;

    const char *const paramValues[] = {param_codigo, param_nome, param_descricao, param_un, param_classe};
    int nParams = 5;

    const char *sql = "INSERT INTO itens (codigo, nome, descricao, un, classe) VALUES ($1, $2, $3, $4, $5) RETURNING iditem";

    result = PQexecParams(conn, sql, nParams, NULL, paramValues, NULL, NULL, 0);
    int cod = PQresultStatus(result);
    if (cod != PGRES_TUPLES_OK) {
        PQclear(result);
        gchar **message = g_strsplit (PQerrorMessage(conn), "DETALHE:  ", -1);
        return message[1];
    }

    if (PQntuples(result) > 0 && PQnfields(result) > 0)
    {
        // Get the value from the first row and first column
        char *id_str = PQgetvalue(result, 0, 0);
        last_insert_id = atoi(id_str);
        message = g_strdup_printf("Inserido 1 registro com ID %d", last_insert_id);
        char *array[] = {id_str, "0", "Implantação do Estoque", "I", NULL};
        GtkStringList *list = gtk_string_list_new ((const char* const*) array);
        InsertMovimento(list);
        PQclear(result);
        PQfinish(conn);
        return message;
    } 
    
}

char *UpdateItem(GtkStringList *list)
{
    PGconn *conn = connect();
    PGresult *result;
    char *message;

    const char *iditem = gtk_string_list_get_string(list, 0);
    const char *codigo = gtk_string_list_get_string(list, 1);
    const char *nome = gtk_string_list_get_string(list, 2);
    const char *descricao = gtk_string_list_get_string(list, 3);
    const char *un = gtk_string_list_get_string(list, 4);
    const char *classe = gtk_string_list_get_string(list, 5);
    
    const char *const paramValues[] = {codigo, nome, descricao, un, classe, iditem};
    int nParams = 6;

    const char *sql = "UPDATE itens SET codigo = $1, nome = $2, descricao = $3, un = $4, classe = $5 WHERE iditem = $6";

    result = PQexecParams(conn, sql, nParams, NULL, paramValues, NULL, NULL, 0);

    message = "Atualizado 1 registro em itens";
    char *array[] = {(char*)iditem, "0", "Item Atualizado", "A", NULL};
    list = gtk_string_list_new ((const char* const*) array);
    InsertMovimento(list);
    PQclear(result);
    PQfinish(conn);
    return message;

}

char *DeleteItem(const char *iditem)
{
    PGconn *conn = connect();
    PGresult *result;
    GtkStringList *list;
    char *message;

    char *sql = "UPDATE itens SET deleted = 1 WHERE iditem = $1";
    
    const char *paramValues[] = {iditem};
    int nParams = 1;

    result = PQexecParams(conn, sql, nParams, NULL, paramValues, NULL, NULL, 0);

    message = "Excluído 1 registro em itens";
    char *array[] = {(char*)iditem, "0", "Item Excluído", "X", NULL};
    list = gtk_string_list_new ((const char* const*) array);
    InsertMovimento(list);
    PQclear(result);
    PQfinish(conn);
    return message;
}

/*****************************************************************************************************************************************************/

/***************************************** classes ***************************************************************************************************/

GListStore *GetClasses()
{
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);
    GtkStringList *list;
    PGresult *result;
    
    char *sql = "SELECT idclasse, classe, codigo FROM classes ORDER BY classe";

    PGconn *conn = connect();

    result = PQexec(conn, sql);

    PQfinish(conn);

    int rows = PQntuples(result);
    
    for (int i = 0; i < rows; i++)
    {
        char *array[] = {PQgetvalue(result, i, 0), PQgetvalue(result, i, 1), PQgetvalue(result, i, 2), NULL};
        list = gtk_string_list_new ((const char* const*) array);
        g_list_store_append(store, list);
    }
    
    PQclear(result);

    return store;
}

GListStore *GetItemClasse(char *idclasse)
{
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);
    GtkStringList *list;
    char *sql;
    
    sql =  "SELECT itens.iditem, itens.codigo, itens.nome, itens.descricao, itens.quantidade, itens.un, classes.classe FROM itens INNER JOIN classes \
    ON itens.classe = classes.idclasse WHERE itens.deleted = 0 AND itens.classe = $1 ORDER BY itens.nome";
    
    PGconn *conn = connect();
    PGresult *result;

    const char *paramValues[1];
    char like_pattern[100];
    snprintf(like_pattern, sizeof(like_pattern), "%s", idclasse);
    
    paramValues[0] = like_pattern;

    result = PQexecParams(conn, sql, 1, NULL, paramValues, NULL, NULL, 0 );

    int rows = PQntuples(result);
    
    for (int i = 0; i < rows; i++)
    {
        char *array[] = {PQgetvalue(result, i, 0), PQgetvalue(result, i, 1), PQgetvalue(result, i, 2), PQgetvalue(result, i, 3), PQgetvalue(result, i, 4), 
        PQgetvalue(result, i, 5), PQgetvalue(result, i, 6), NULL};
        list = gtk_string_list_new ((const char* const*) array);
        g_list_store_append(store, list);
    }
    PQclear(result);
    
    return store;
}

char *InsertNovaClasse(GtkStringList *list)
{
    const char *codigo = gtk_string_list_get_string(list, 0);
    const char *classe = gtk_string_list_get_string(list, 1);
    int last_insert_id = -1;
    char *message;
    
    PGconn *conn = connect();
    PGresult *result;

    const char *param_codigo = codigo;
    const char *param_classe_ = classe;

    const char *const paramValues[] = {param_codigo, param_classe_};
    int nParams = 2;

    const char *sql = "INSERT INTO classes (codigo, classe) VALUES ($1, $2) RETURNING idclasse";

    result = PQexecParams(conn, sql, nParams, NULL, paramValues, NULL, NULL, 0);
    int cod = PQresultStatus(result);
    if (cod != PGRES_TUPLES_OK) {
        PQclear(result);
        gchar **message = g_strsplit (PQerrorMessage(conn), "DETALHE:  ", -1);
        return message[1];
    }

    if (PQntuples(result) > 0 && PQnfields(result) > 0) {
        // Get the value from the first row and first column
        char *id_str = PQgetvalue(result, 0, 0);
        last_insert_id = atoi(id_str);
        message = g_strdup_printf("Inserido 1 registro com ID %d", last_insert_id);
        printf("%s\n", message);
        PQclear(result);
        PQfinish(conn);
        return message;
    } 
    
}


/**************************************************************************************************************************************************/

/********************************************* movimento ******************************************************************************************/
GListStore *GetMovimento(char *dataini, char *datafin, const char *codigo)
{
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);
    GtkStringList *list;
    char sql[1000], temp_sql[100];
    int nParams = 0;
    
    sprintf(sql, "SELECT movimento.idmov, movimento.iditem, itens.codigo, itens.nome, itens.descricao, movimento.quantidade, itens.un, \
    TO_CHAR(movimento.data, 'DD/MM/YYYY'), movimento.obs, movimento.tipo FROM movimento INNER JOIN itens ON movimento.iditem = itens.iditem \
    WHERE movimento.data BETWEEN $1 AND $2");

    PGconn *conn = connect();
    PGresult *result;

    const char *paramValues[3];

    paramValues[0] = dataini;
    paramValues[1] = datafin;

    nParams = 2;

    if (strcmp(codigo, "") != 0)
    {
        sprintf(temp_sql," AND itens.codigo = $3");
        strcat(sql, temp_sql);
        paramValues[2] = codigo;
        nParams += 1;
    }
    
    result = PQexecParams(conn, sql, nParams, NULL, paramValues, NULL, NULL, 0 );
    int cod = PQresultStatus(result);
    if (cod != PGRES_TUPLES_OK) {
        PQclear(result);
        printf("%s\n", PQerrorMessage(conn));
        return NULL;
    }
    int rows = PQntuples(result);
    
    for (int i = 0; i < rows; i++)
    {
        char *array[] = {PQgetvalue(result, i, 0), PQgetvalue(result, i, 1), PQgetvalue(result, i, 2), PQgetvalue(result, i, 3), PQgetvalue(result, i, 4), 
        PQgetvalue(result, i, 5), PQgetvalue(result, i, 6),PQgetvalue(result, i, 7), PQgetvalue(result, i, 8), PQgetvalue(result, i, 9), NULL};
        list = gtk_string_list_new ((const char* const*) array);
        g_list_store_append(store, list);
    }
    PQclear(result);
    
    return store;
    
}

static void InsertMovimento(GtkStringList *list)
{
    const char *iditem = gtk_string_list_get_string (list, 0);
    const char *quantidade = gtk_string_list_get_string (list, 1);
    const char *obs = gtk_string_list_get_string (list, 2);
    const char *tipo = gtk_string_list_get_string (list, 3);

    PGconn *conn = connect();
    PGresult *result;

    const char *const paramValues[] = {iditem, quantidade, obs, tipo};
    int nParams = 4;

    const char *sql = "INSERT INTO movimento(iditem, quantidade, obs, tipo) VALUES($1, $2, $3, $4)";

    result = PQexecParams(conn, sql, nParams, NULL, paramValues, NULL, NULL, 0);
    int cod = PQresultStatus(result);
    if (cod != PGRES_COMMAND_OK) {
        PQclear(result);
        gchar **message = g_strsplit (PQerrorMessage(conn), "DETALHE:  ", -1);printf("%s\n", message);
        return;
    }

}

/**************************************************************************************************************************************************/

/************************************* estoque ****************************************************************************************************/
char *EntradaEstoque(const char *iditem, char *quantidade)
{
    PGconn *conn = connect();
    PGresult *result;
    GtkStringList *list;
    char *message = "", quant[10];

    char *sql = "UPDATE itens SET quantidade = $1 WHERE iditem = $2";
    
    const char *paramValues[] = {quantidade, iditem};
    int nParams = 2;

    result = PQexecParams(conn, sql, nParams, NULL, paramValues, NULL, NULL, 0);

    int cod = PQresultStatus(result);
    if (cod != PGRES_COMMAND_OK) {
        PQclear(result);
        gchar **message = g_strsplit (PQerrorMessage(conn), "DETALHE:  ", -1);printf("%s\n", PQerrorMessage(conn));
        return "";
    }

    message = "Atualizado 1 registro em itens";
    char *array[] = {(char*)iditem, quantidade, "Entrada para o estoque", "E", NULL};
    list = gtk_string_list_new ((const char* const*) array);
    InsertMovimento(list);
    PQclear(result);
    PQfinish(conn);
    return message;
}

char *SaidaEstoque(const char *iditem, char *quantidade)
{
    PGconn *conn = connect();
    PGresult *result;
    GtkStringList *list;
    char *message = "", quant[10];

    char *sql = "UPDATE itens SET quantidade = $1 WHERE iditem = $2";
    
    const char *paramValues[] = {quantidade, iditem};
    int nParams = 2;

    result = PQexecParams(conn, sql, nParams, NULL, paramValues, NULL, NULL, 0);

    int cod = PQresultStatus(result);
    if (cod != PGRES_COMMAND_OK) {
        PQclear(result);
        gchar **message = g_strsplit (PQerrorMessage(conn), "DETALHE:  ", -1);printf("%s\n", PQerrorMessage(conn));
        return "";
    }

    message = "Atualizado 1 registro em itens";
    char *array[] = {(char*)iditem, quantidade, "Saída do estoque", "S", NULL};
    list = gtk_string_list_new ((const char* const*) array);
    InsertMovimento(list);
    PQclear(result);
    PQfinish(conn);
    return message;
}

/**************************************************************************************************************************************************/

/*
https://www.postgresql.org/docs/current/libpq-exec.html
https://halleyoliv.gitlab.io/pgdocptbr/libpq-exec.html

Para resetar campo serial:
ALTER SEQUENCE your_table_name_your_column_name_seq RESTART WITH 1;

Para formatar data:
SELECT TO_CHAR(CURRENT_DATE, 'Month DD, YYYY');

Para alterar default value de coluna;
ALTER TABLE ALTER COLUMN column_name SET DEFAULT default_value;
CURRENT_TIMESTAMP
*/