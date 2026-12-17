#include "legend_config.h"
#include "token.h"
#include "front.h"
#include "mmu.h"
#include "log.h"
#include "assemble.h"

Errors_legend
dump_ast_dot ( const legend_man_t* man, const char* filename );


int main ( void )
{
    logger_open();
    legend_man_t man = {};

    init_mmu( &man );

    handle_token( &man, "legend.txt" );

    range_code( &man );

    assemble_legend( &man );

    dump_ast_dot( &man, "ast.dot" );
    logger_close();
}
