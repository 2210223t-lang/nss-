#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <cctype>

#include "legend_config.h"
#include "log.h"
#include "util.h"
#include "mmu_essentials.h"



static Errors_legend
handle_word ( legend_man_t* man, char** cursor, node_t** curr )
{
    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    char* name = nullptr;
    uint32_t n = 0;

    sscanf( *cursor, "%m[a-zA-Z_]%n", &name, &n );

    node_t* result =  Newnode( man, VARIA_CODE, node_data_t{ .sent = name }, *curr, nullptr );
    checki( result, "Error: nullptr node allocation" );

    if ( *curr )
        ( *curr )->right = result;

    *curr = result;
    ( *cursor ) += n;

    return Success_leg;
}


static Errors_legend
handle_num( legend_man_t* man, char** cursor, node_t** curr )
{
    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    char* cursor_back = nullptr;
    node_t* res = nullptr;
    double val = strtod( *cursor, &cursor_back );

    *cursor = cursor_back;

    res = Newnode( man, KONST_CODE, node_data_t{ .konst = val }, *curr, nullptr );

    if ( *curr )
        ( *curr )->right = res;

    *curr = res;
    return Success_leg;
}


static bool
is_opera ( char cursor )
{
    assert( cursor );

    if ( cursor == '-' || cursor == '+' || cursor == '|' ||
         cursor == '/' || cursor == '*' || cursor == '=' ||
         cursor == '>' || cursor == '<' )
        return true;

    return false;
}


static Errors_legend
handle_opera ( legend_man_t* man, char** cursor, node_t** curr )
{
    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    char* val = nullptr;
    node_t* res = nullptr;
    uint32_t offset = 0;

    sscanf( *cursor, "%m[+=-|<>/]%n", &val, &offset );

    res = Newnode( man, OPERA_CODE, node_data_t{ .sent = val }, *curr, nullptr );

    if ( *curr )
        ( *curr )->right = res;

    ( *cursor ) += offset;
    *curr = res;

    return Success_leg;
}



Errors_legend
tokenize ( legend_man_t* man, char* text )
{
    assert( man );
    assert( text );

    char* cursor = text;
    node_t* curr = nullptr;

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
                if ( isalpha( *cursor ) )
                    handle_word( man, &cursor, &curr );
                else if ( isdigit( *cursor ) )
                    handle_num( man, &cursor, &curr );
                else if ( is_opera( *cursor ) )
                    handle_opera( man, &cursor, &curr );
                else
                    fprintf( stderr, "Error in %zd position", cursor - text );
                    return Error_leg;
        }
    }



}
