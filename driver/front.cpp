#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>
#include <utility>

#include "dsl.h"
#include "legend_config.h"
#include "log.h"

// RENAME: get_expression, ...

#define upd_free_elem do {\
                            if ( !free->left )\
                                free->right = Newnode( man, OPERA_CODE, { .opera = COMMA_INTERP }, nullptr, nullptr );\
                            free = free->right;\
                            free->left = res;\
                        } while( 0 )\


static Errors_legend get_G   ( legend_man_t* man, node_t* curr );
static node_t* get_Function  ( legend_man_t* man, node_t* curr );
static node_t* get_Main      ( legend_man_t* man, node_t* curr );
static node_t* get_Params    ( legend_man_t* man, node_t* curr );
static node_t* get_Body      ( legend_man_t* man, node_t* curr );
static node_t* get_Statement ( legend_man_t* man, node_t* curr );
static node_t* get_For       ( legend_man_t* man, node_t* curr );
static node_t* get_While     ( legend_man_t* man, node_t* curr );
static node_t* get_If        ( legend_man_t* man, node_t* curr );


static node_t*
get_Function ( legend_man_t* man, node_t* curr )
{
    assert( man );
    assert( curr );
    assert( free );

    node_t* name = curr->right;
    node_t* res = name->right;

    if ( curr->type == OPERA_CODE && curr->data.opera == FUNCTION_INTERP &&
         name->type == VARIA_CODE )
    {
        name->type = FUNC_CODE;

        return name;
    }
    else
    {
        printlg( "Error: incorrect formula in %zu line.\n\n", curr->line );
        abort();
    }
}


static Errors_legend
get_G ( legend_man_t* man )
{
    assert( man );

    node_t* free = man->code.top;
    node_t* res = free->right;

    while ( res->type == OPERA_CODE &&
            res->data.opera == FUNCTION_INTERP )
    {
        res = get_Function( man, res );

        upd_free_elem;
    }

    if ( res->type == OPERA_CODE &&
         res->data.opera == MAIN_INTERP )
    {
        res = get_Main( man, res );

        upd_free_elem;
    }
    else
    {
        printlg( "Error: legend." );//TODO add better, mb legend-related logging
        return Error_leg;
    }
    return Success_leg;
}

Errors_legend
range_code ( legend_man_t* man )
{
    assert( man );

    node_t* curr = man->code.top;
    get_G( man, man->code.top );
    //TODO mb implement asm inline


    return Success_leg;
}
