#include <getopt.h>
#include <assert.h>
#include <stdio.h>

#include "legend_config.h"
#include "token.h"
#include "front.h"
#include "mmu.h"
#include "log.h"
#include "assemble.h"
#include "cross.h"
#include "middle.h"
#include "util.h"


bool
read_ast_mode ( legend_man_t* man )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );

    printdb( "Starting mode of converting legend into byn format.\n\n" );

    if ( handle_token( man, optarg ) != Success_Legend )
    {
        printdb( "Error: tokenizer failure.\n\n" );
        return false;
    }
    if ( range_code( man ) != Success_Legend  )
    {
        printdb( "Error: lexer failure.\n\n" );
        return false;
    }
    if ( simplify_func( man->code.top ) != Success_Legend )
    {
        printdb( "Error: middle-end failure.\n\n" );
        return false;
    }
    if ( write( man ) != Success_Legend )
    {
        printdb( "Error: writing into byn format failure.\n\n" );
        return false;
    }
    return true;
}


bool
compile_leg ( legend_man_t* man )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );

    printdb( "Starting compiling mode from legend lang.\n\n" );

    if ( handle_token( man, optarg ) != Success_Legend )
    {
        printdb( "Error: tokenizer failure.\n\n" );
        return false;
    }
    if ( range_code( man ) != Success_Legend  )
    {
        printdb( "Error: lexer failure.\n\n" );
        return false;
    }
    if ( simplify_func( man->code.top ) != Success_Legend )
    {
        printdb( "Error: middle-end failure.\n\n" );
        return false;
    }
    if ( !assemble_legend( man ) )
    {
        printdb( "Error: assembling failure.\n\n" );
        return false;
    }
    return true;
}


bool
write_leg ( legend_man_t* man )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    printdb( "Starting mode of writing legend lang from byn format.\n\n" );

    if ( read( man, optarg ) != Success_Legend )
    {
        printdb( "Error: reading ast byn forman.\n\n" );
        return false;
    }
    FILE* out = fopend( "code/cross.txt", "w" );
    if ( print_legend( man, out ) != Success_Legend )
    {
        printdb( "Error: printing legend lang.\n\n" );
        return false;
    }
    return true;
}


bool
terminal ( int argc, char** argv, legend_man_t* man )
{

    assert( man );

    FILE* out = 0;
    int ch = 0;
    int mode = 0;

    man->stat = Success_Legend;
    man->verbose = false;

    while ( ( ch = getopt( argc, argv, "vr:c:w:" ) ) != -1 )
    {
        switch ( ch )
        {
            case 'r':
                mode = 1;
                break;

            case 'c':
                mode = 2;
                break;

            case 'w':
                mode = 3;
                break;

            case 'v':
                man->verbose = true;
                break;

            default:
                printf( "Getopt failure, try again\n" );
                return 0;
        }
    }

    if ( mode == 1 )
        return read_ast_mode( man );
    else if ( mode == 2 )
        return compile_leg( man );
    else if ( mode == 3 )
        return write_leg( man );

    return false;
}



int main ( int argc, char** argv )
{
    logger_open();
    legend_man_t man = {};

    init_mmu( &man );

    terminal( argc, argv, &man );

    logger_close();
}
