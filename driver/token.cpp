#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <cctype>

#include "../legend_config.h"
#include "../debug/log.h"
#include "../debug/util.h"



int
tokenize ( legend_man* man, char* text )
{
    assert( man );
    assert( text );

    char* cursor = text;


    while ( true )
    {
        switch ( *cursor )
        {
            case '$'://TODO maybe change final char
                printlg( "End of tokenization.\n\n" );
                return Success_leg;

            case '\0':
                printlg( "Failed tokenization: missing final symbol.\n\n" );
                return Error_leg;

            case ' ': cursor++; break;

            default:
                if ( isalpha( *cursor ) )//FIXME check correctness
                    handle_word( man, &cursor );
                else if ( isdigit( *cursor ) )
                    handle_num( man, &cursor );
                else if ( is_opera( *cursor ) )
                    handle_opera( man, &cursor );
                else
                    fprintf( stderr, "Error in %zd position", cursor - text );
                    return Error_leg;
        }
    }



}
