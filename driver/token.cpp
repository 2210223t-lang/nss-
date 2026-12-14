#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <cctype>

#include "legend_config.h"
#include "log.h"
#include "util.h"
#include "mmu_essentials.h"


static const terminal_word list[ 100 ] = { { "gains", PLUS }, { "forfeits", MINUS },
    { "-|==>", MORE }, { "<==|-", LESS }, { "magnified", MUL }, { "divided", DIV }, { "(", OPEN_BRACKET },
    { ")", CLOS_BRACKET }, { nullptr, 0 } };


static char*
read_opera ( char** cursor )
{
    assert( cursor );

    int count = 0;
    char* res = nullptr;

     while ( **cursor == ')' && **cursor == '(' || **cursor == '=' || **cursor == '>' || **cursor == '<' ||
                **cursor == '-' || **cursor == '|' || **cursor == '/' )
        {
            count++;
            ( *cursor )++;
        }
        res = ( char* ) calloc( count + 1, sizeof ( char ) );
        checkp( res, "Error: can't allocate enough space" );

        memcpy( res, ( *cursor ) - count, count );
        res[ count ] = '\0';
        return res;

}


static char*
read_word ( char** cursor )
{
    assert( cursor );

    int count = 0;
    char* res = nullptr;

    while( ( 'a' <= **cursor && **cursor <= 'z' ) ||
               ( 'A' <= **cursor && **cursor <= 'Z' ) || **cursor == '_' )
    {
        ( *cursor )++;
        count++;
    }

    res = ( char* ) calloc( count + 1, sizeof ( char ) );
    checkp( res, "Error: can't allocate enough space" );

    memcpy( res, ( *cursor ) - count, count );
    res[ count ] = '\0';
    return res;
}


static Errors_legend
handle_word ( legend_man_t* man, char** cursor, node_t** curr )
{
    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    node_t* res = nullptr;
    char* name = nullptr;
    uint32_t n = 0;
    int i = 0;

    name = read_word( cursor );

    while ( list[ i ].label && !res )
    {
        if ( !strcmp( list[ i ].label, name ) )
            res = Newnode( man, OPERA_CODE, { .opera = list[ i ].code }, *curr, nullptr );
        i++;
    }
    if ( !res )
        res =  Newnode( man, VARIA_CODE, node_data_t{ .sent = name }, *curr, nullptr );
    checki( res, "Error: nullptr node allocation" );

    if ( *curr )
        ( *curr )->right = res;

    *curr = res;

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
         cursor == '>' || cursor == '<' || cursor == ')' ||
         cursor == '(' )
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
    int code = 0;
    uint32_t offset = 0;
    int i = 0;

    val = read_opera( cursor );

    while ( list[ i ].label && !res )
    {
        if ( !strcmp( list[ i ].label, val ) )
            res = Newnode( man, OPERA_CODE, node_data_t{ .opera = list[ i ].code }, *curr, nullptr );
        i++;
    }
    if ( !res )
        res = Newnode( man, SENT_CODE, node_data_t{ .sent = val }, *curr, nullptr );

    if ( *curr )
        ( *curr )->right = res;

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
                {
                    fprintf( stderr, "Error in %zd position", cursor - text );
                    return Error_leg;
                }
        }
    }
}
