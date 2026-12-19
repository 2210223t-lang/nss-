#include <getopt.h>

#include "legend_config.h"
#include "token.h"
#include "front.h"
#include "mmu.h"
#include "log.h"
#include "assemble.h"
#include "cross.h"
#include "middle.h"


bool
terminal ( int argc, char** argv, legend_man_t* man )
{

    int ch = 0;

    while ( ( ch = getopt( argc, argv, "r:c:w:" ) ) != -1 )
    {
        switch ( ch )
        {
            case 'r':
                if ( handle_token( man, optarg ) != Success_leg ||
                     range_code( man ) != Success_leg ||
                     simplify_func( man->code.top ) != Success_leg )
                    printf( "Error fo reading\n" );
                write( man );
                return true;

            case 'c':
                if ( handle_token( man, optarg ) != Success_leg ||
                     range_code( man ) != Success_leg ||
                     simplify_func( man->code.top ) != Success_leg )
                    printf( "Error fo reading\n" );
                return assemble_legend( man );

            case 'w':
                if ( read( man, optarg ) != Success_leg )
                {
                    fprintf( stderr, "Cannot read AST dump: %s\n", optarg );
                    return false;
                }
                return print_legend( man, fopen( "code/cross.txt", "w" ) ) == Success_leg;

            default:
                printf( "Getopt failure, try again\n" );
                return 0;
        }
    }
    return 0;
}



int main ( int argc, char** argv )
{
    logger_open();
    legend_man_t man = {};

    init_mmu( &man );

    terminal( argc, argv, &man );

    logger_close();
}
