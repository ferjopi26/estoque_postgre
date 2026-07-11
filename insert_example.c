#include <stdio.h>
#include <stdlib.h>
#include <libpq-fe.h>

static void exit_nicely(PGconn *conn) {
    PQfinish(conn);
    exit(1);
}

int main() {
    const char *conninfo;
    PGconn *conn;
    PGresult *res;

    /* Connection string: adjust dbname, user, and password as needed */
    conninfo = "dbname=test_db user=postgres password=your_password host=localhost port=5432";

    /* Connect to the database */
    conn = PQconnectdb(conninfo);

    /* Check to see that the backend connection was successfully made */
    if (PQstatus(conn) != CONNECTION_OK) {
        fprintf(stderr, "Connection to database failed: %s", PQerrorMessage(conn));
        exit_nicely(conn);
    }

    /* Data to be inserted */
    const char *product_name = "Widget A";
    const char *quantity_str = "15"; // Pass numeric values as strings

    /* Set up parameters for the INSERT statement */
    const char *const paramValues[] = {product_name, quantity_str};
    int nParams = 2;

    /* The SQL statement with placeholders $1, $2, etc. */
    const char *sql_query = "INSERT INTO products (name, quantity) VALUES ($1, $2)";

    /* Execute the query using PQexecParams to use parameters */
    res = PQexecParams(conn,
                       sql_query,
                       nParams,      /* number of parameters */
                       NULL,         /* paramTypes: allow server to infer types */
                       paramValues,  /* paramValues: the actual data (as strings) */
                       NULL,         /* paramLengths: ignored for text format */
                       NULL,         /* paramFormats: ignored for text format */
                       0);           /* resultFormat: text */

    /* Check the result status */
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "INSERT failed: %s", PQerrorMessage(conn));
        PQclear(res);
        exit_nicely(conn);
    }

    printf("Record inserted successfully!\n");

    /* Clear result and close connection */
    PQclear(res);
    PQfinish(conn);

    return 0;
}
