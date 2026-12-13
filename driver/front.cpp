#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>

#include "dsl.h"
#include "legend_config.h"
#include "mmu_essentials.h"

char* s = nullptr;



node_t*
get_e ( legend_man_t* man, char** c );


node_t*
get_var ( legend_man_t* man, char** c )
{
    assert( man );
    assert( c );
    assert( *c );

    char* name = nullptr;
    uint32_t n = 0;

    sscanf( *c, "%m[a-zA-Z_]%n", &name, &n );



    return Newnode( man, VARIA_CODE, node_data_t{ .sent = name }, nullptr, nullptr );
}


node_t*
get_n ( legend_man_t* man, char** c )
{
    double val = 0;
    bool was_dot = false;
    uint32_t power = 0;
    char* endp = 0;

    val = strtod( *c, &endp );
    while ( '0' <= **c &&
                   **c <= '9' )
    {
        val = **c - '0' + val * 10;
        ( *c )++;
        if ( was_dot )
            power++;
        if ( **c == '.' && !was_dot )
        {
            was_dot = true;
            ( *c )++;
        }
        else if ( **c == '.' )
            abort();
    }
    return __KON( val / pow( 10, power ) );
}


node_t*
get_p ( legend_man_t* man, char** c )
{
    if ( **c == '(' )
    {
        c++;
        node_t* val = get_e( man, c );
        assert( **c == ')' );
        c++;
        return val;
    }
    else if ( ( 'a' <= **c && **c <= 'z' ) ||
              ( 'A' <= **c && **c <= 'Z' ) )
        get_var( man, c );
    else
        return get_n( man, c );
}


node_t*
get_f ( legend_man_t* man, char** c )
{
    assert( man );
    assert(  c );
    assert( *c );



}


node_t*
get_t ( legend_man_t* man, char** c )
{
    node_t* val = get_p( man, c );

    while ( **c == '*' || **c == '/' )
    {
        char *backup = *c;
        ( *c )++;

        if ( *backup == '*' )
            val = __MUL( val, get_p( man, c ) );
        else
            val = __DIV( val, get_p( man, c ) );
    }
    return val;
}


node_t*
get_e ( legend_man_t* man, char** c )
{
    node_t* val = get_t( man, c );

    while ( **c == '+' || **c == '-' )
    {
        char *backup = *c;
        ( *c )++;
        node_t* val2 = get_e( man, c );

        if ( *backup == '+' )
            val = __ADD( val, val2 );
        else
            val = __SUB( val, val2 );
    }
    return val;
}


node_t*
get_g ( legend_man_t* man, char *str )
{
    double val = 0;

    char *c = str;
    return get_e( man, &c );
}


Errors_legend
convert_code ( legend_man_t* man, char* code )
{

    man->code.top = get_g( man, code );

    free( s );
    return Success_leg;
}
