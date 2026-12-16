#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>

#include "dsl.h"
#include "legend_config.h"

// RENAME: get_expression, ...

node_t*
get_e ( legend_man_t* man, node_t** curr );


node_t*
get_var ( legend_man_t* man, node_t** curr )
{
    assert( man );
    assert( curr );

    node_t* backup = *curr;
    *curr = ( *curr )->right;

    //TODO add variable list
    return backup;
}


node_t*
get_n ( legend_man_t* man, node_t** curr )
{
    assert( man );
    assert( curr );

    ( *curr )->type = KONST_CODE;

    node_t* backup = *curr;
    *curr = ( *curr )->right;

    return backup;
}


node_t*
get_p ( legend_man_t* man, node_t** curr )
{
    assert( man );
    assert( curr );
    assert( *curr );

    if ( ( *curr )->type == OPERA_CODE && ( *curr )->data.opera == OPEN_BRACKET_INTERP )//TODO add '(' definition
    {
        node_t* backup = *curr;
        node_t* val = get_e( man, curr );
        backup->left = val;
        assert( ( *curr )->type );
        *curr = ( *curr )->right;
        return backup;
    }
    else if ( ( *curr )->type == VARIA_CODE )
        return get_var( man, curr );
    else
        return get_n( man, curr );
}


node_t*
get_f ( legend_man_t* man, node_t** curr )
{
    assert( man );
    assert( curr );
    assert( *curr );

    assert( man );
    assert(  curr );
    assert( *curr );



}


node_t*
get_t ( legend_man_t* man, node_t** curr )
{
    assert( man );
    assert( curr );
    assert( *curr );

    node_t* val = get_p( man, curr );

    while ( ( *curr )->type == OPERA_CODE &&
          ( ( *curr )->data.opera == MUL_INTERP || ( *curr )->data.opera == DIV_INTERP ) )
    {
        node_t* backup = *curr;
        *curr = ( *curr )->right;

        if ( backup->data.opera == MUL_INTERP )
            val = __MUL( val, get_p( man, curr ) );
        else
            val = __DIV( val, get_p( man, curr ) );
    }
    return val;
}


node_t*
get_e ( legend_man_t* man, node_t** curr )
{
    assert( man );
    assert( curr );
    assert( *curr );

    node_t* val = get_t( man, curr );

    while ( ( *curr )->type == OPERA_CODE &&
          ( ( *curr )->data.opera == PLUS_INTERP || ( *curr )->data.opera == MINUS_INTERP ) )
    {
        node_t* backup = *curr;
        *curr = ( *curr )->right;
        node_t* val2 = get_e( man, curr );

        if ( backup->data.opera == PLUS_INTERP )
            val = __ADD( val, val2 );
        else
            val = __SUB( val, val2 );
    }
    return val;
}


node_t*
get_func ( legend_man_t* man, node_t** curr  )
{
    assert( man );
    assert( curr );
    assert( *curr );

    double val = 0;

    // if ( )

    return get_e( man, &man->code.top );
}


Errors_legend
range_code ( legend_man_t* man )
{
    assert( man );

    node_t* curr = man->code.top;
    man->code.top = get_func( man, &curr );
    //TODO mb implement asm inline


    return Success_leg;
}
