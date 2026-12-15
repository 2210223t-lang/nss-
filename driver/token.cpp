#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <cctype>

#include "legend_config.h"
#include "log.h"
#include "util.h"
#include "mmu_essentials.h"


static const terminal_word list[ 100 ] = { { "gains", PLUS_INTERP }, { "forfeits", MINUS_INTERP },
    { "-|==>", MORE_INTERP }, { "<==|-", LESS_INTERP }, { "magnified", MUL_INTERP }, { "divided", DIV_INTERP },
    { "(", OPEN_BRACKET_INTERP }, { "knight", VARIABLE_INTERP }, { "chapter", FUNCTION_INTERP },
    { "with_honour", EQUAL_INTERP }, { "legend", MAIN_INTERP },
    { ")", CLOS_BRACKET_INTERP }, { ",", COMMA_INTERP }, { "*", MUL_INTERP }, { "/", DIV_INTERP }, { nullptr, 0 } };


static bool
is_opera ( char cursor );


static char*
read_opera ( char** cursor )
{
    assert( cursor );

    int count = 0;
    char* res = nullptr;

    if ( **cursor == '(' || **cursor == ')' || **cursor == ',' )
    {
        ( *cursor )++;
        return strndup( ( ( *cursor ) - 1 ), 1 );
    }

     while ( **cursor == '=' || **cursor == '>' || **cursor == '<' ||
             **cursor == '-' || **cursor == '|' || **cursor == '/' || **cursor == '*' || **cursor == '+' )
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

static void
handle_error ( char* cursor, const size_t line )
{
    assert( cursor );

    printlg( "Error in %zu line. Incorrect word: <" );
    while ( is_opera( *cursor ) ||
           ( 'a' <= *cursor && *cursor <= 'z' ) ||
           ( 'A' <= *cursor && *cursor <= 'Z' ) || *cursor == '_' )
    {
        printlg( "%c", *cursor );
        cursor++;
    }
    printlg( ">\n\n" );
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
handle_word ( legend_man_t* man, char** cursor, node_t** curr, size_t line )
{
    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );
    assert( line );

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

    res->line = line;

    if ( *curr )
        ( *curr )->right = res;

    *curr = res;


    return Success_leg;
}


static Errors_legend
handle_num( legend_man_t* man, char** cursor, node_t** curr, const size_t line )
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

    res->line = line;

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
         cursor == '(' || cursor == ',' )
        return true;

    return false;
}


static Errors_legend
handle_opera ( legend_man_t* man, char** cursor, node_t** curr, const size_t line )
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
    {
        handle_error( *cursor, line );
        return Error_leg;
    }
    res->line = line;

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
    int line = 0;
    node_t* root = Newnode( man, OPERA_CODE, { .opera = ROOT_INTERP }, nullptr, nullptr );
    man->code.top = root;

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
            case '\n': cursor++; line++; break;

            default:
                if ( isalpha( *cursor ) )
                    checki( handle_word(  man, &cursor, &root, line ) != Error_leg, "Error: end of tokenization." );
                else if ( isdigit( *cursor ) )
                    checki( handle_num(   man, &cursor, &root, line ) != Error_leg, "Error: end of tokenization." );
                else if ( is_opera( *cursor ) )
                    checki( handle_opera( man, &cursor, &root, line ) != Error_leg, "Error: end of tokenization." );
                else
                {
                    fprintf( stderr, "Error in %zd position", cursor - text );
                    return Error_leg;
                }
        }
    }
}
