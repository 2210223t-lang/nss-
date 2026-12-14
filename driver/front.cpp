#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "dsl.h"
#include "legend_config.h"
#include "mmu_essentials.h"

char* s = nullptr;



node_t*
get_e ( legend_man_t* man, node_t* prev, node_t* curr );


node_t*
get_var ( legend_man_t* man, node_t* prev, node_t* curr )
{
    assert( man );
    assert( curr );

    curr->type = VARIA_CODE;
    //TODO add variable list
    return curr;
}


node_t*
get_n ( legend_man_t* man, node_t* prev, node_t* curr )
{
    assert( man );
    assert( curr );

    curr->type = VARIA_CODE;
    return curr;
}


node_t*
get_p ( legend_man_t* man, node_t* prev, node_t* curr )
{
    if ( curr->type != KONST_CODE && !strcmp( curr->data.sent, "(" ) )//TODO add '(' definition
    {
        curr->type = OPERA_CODE;
        curr->data.opera = OPEN_BRACKET;
        prev = curr;
        curr = curr->right;
        node_t* val = get_e( man, prev, curr );
        assert( !strcmp( curr->data.sent, ")" ) );
        curr->data;
        return val;
    }
    else if ( ( 'a' <= **c && **c <= 'z' ) ||
              ( 'A' <= **c && **c <= 'Z' ) )
        get_var( man, c );
    else
        return get_n( man, c );
}


node_t*
get_f ( legend_man_t* man, node_t* prev, node_t* curr )
{
    assert( man );
    assert(  c );
    assert( *c );



}


node_t*
get_t ( legend_man_t* man, node_t* prev, node_t* curr )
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
get_e ( legend_man_t* man, node_t* prev, node_t* curr )
{
    node_t* val = get_t( man, prev, curr );

    while ( curr->type != KONST_CODE_CODE &&
          ( !strcmp( curr->data.sent, '+' ) || !strcmp( curr->data.sent, "gains" ) ||
            !strcmp( curr->data.sent, '-' ) || !strcmp( curr->data.sent, "forfeits" ) ) )
    {
        node_t* val2 = get_e( man, curr, curr->right );

        if ( !strcmp( curr->data.sent, "+" ) || !strcmp( curr->data.sent, "gains" ) )
            val = __ADD( val, val2 );
        else
            val = __SUB( val, val2 );
    }
    return curr;
}


node_t*
get_g ( legend_man_t* man  )
{
    double val = 0;

    return get_e( man, nullptr, man->code );
}


Errors_legend
range_code ( legend_man_t* man )
{

    man->code.top = get_g( man );

    free( s );
    return Success_leg;
}
