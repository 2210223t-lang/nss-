#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>
#include <utility>

#include "dsl.h"
#include "legend_config.h"
#include "log.h"
#include "util.h"

// RENAME: get_expression, ...

#define upd_free_elem do {\
                            if ( free->left )\
                            {\
                                free->right = Newnode( man, OPERA_CODE, { .opera = COMMA_INTERP }, nullptr, nullptr );\
                                free = free->right;\
                            }\
                            free->left = res;\
                        } while( 0 )\


static Errors_legend get_G   ( legend_man_t* man );
static node_t* get_Function  ( legend_man_t* man, node_t* curr );
static node_t* get_Main      ( legend_man_t* man, node_t* curr );
static node_t* get_Params    ( legend_man_t* man, node_t* curr );
static node_t* get_Body      ( legend_man_t* man, node_t* curr );
static node_t* get_Statement ( legend_man_t* man, node_t* curr );
static node_t* get_For       ( legend_man_t* man, node_t* curr );
static node_t* get_While     ( legend_man_t* man, node_t* curr );
static node_t* get_If        ( legend_man_t* man, node_t* curr );
static node_t* get_Var       ( legend_man_t* man, node_t* curr );
static node_t* cal_Function  ( legend_man_t* man, node_t* curr );
static node_t* get_Formula   ( legend_man_t* man, node_t* curr );



static node_t*
get_While ( )
{
}

static node_t*
get_For ( legend_man_t* man, node_t* curr )
{
    assert( man );
    assert( curr );

    node_t* res = curr->right;
    node_t* free = curr;

    checka( ( res->type != OPERA_CODE && res->data.opera != OPEN_BRACKET_INTERP ), "Missing opening bracket.\n\n" );

    res = res->left;
    free->left = get_Formula( man, res );

    checka( ( res->type != OPERA_CODE && res->data.opera != CLOS_BRACKET_INTERP ), "Missing closing bracket.\n\n" );

    res = res->right;

    checka( ( res->type != OPERA_CODE && res->data.opera !=OPEN_BODY_INTERP ), "Missing opening bracket.\n\n" );

    res = res->right;
    free->right = res;
    res = get_Body( man, res );

    checka( ( res->type != OPERA_CODE && res->data.opera !=THUS_INTERP ), "Missing closing bracket.\n\n" );
    return res->right;
}


static node_t*
get_Statement ( legend_man_t* man, node_t* curr )
{
    assert( man );
    assert( curr );

    node_t* res = curr;

    switch ( curr->type )
    {
        case VARIA_CODE:
            if ( res->right->type == OPERA_CODE && res->right->data.opera == OPEN_BRACKET_INTERP )
                res = cal_Function( man, curr );
            else
                res = get_Var( man, curr );
            break;

        case OPERA_CODE:
            switch( curr->data.opera )
            {
                case IF_INTERP:       res = get_If   ( man, curr ); break;
                case WHILE_INTERP:    res = get_While( man, curr ); break;
                case FOR_INTERP:      res = get_For( man, curr );   break;
                case VARIABLE_INTERP: res = get_Var( man, curr );   break;
                default:
                    printlg( "Error: %zu line. Incorrect formula.\n\n", curr->line );
                    abort();
            }
            break;
        default:
            printlg( "Error %zu line. Incorrect statement.\n\n", curr->line );
            abort();
    }
    return res;
}


static node_t*
get_Body ( legend_man_t* man, node_t* curr )
{
    assert( man );
    assert( curr );

    node_t* res = curr->right;
    node_t* free = curr;

    while ( res->type != OPERA_CODE || res->data.opera != THUS_INTERP )
    {
        upd_free_elem;
        res = get_Statement( man, res );
    }

    if ( res->type != OPERA_CODE || res->data.opera != THUS_INTERP )
    {
        printlg( "Error: %zu line. Missing closing func body.\n\n", res->line );
        abort();
    }
    return res->right;
}


static node_t*
get_Params ( legend_man_t* man, node_t* curr )
{
    assert( man );
    assert( curr );

    node_t* res = curr->right;
    node_t* free = curr;

    do {
        free->right = res;
        res = res->right;
        free = free->right;

        free->left = res;
        if ( res->type != VARIA_CODE )
        {
            printlg( "Error: %zu line: missing expected variable.\n\n", res->line );
            abort();
        }
    } while ( res->type == OPERA_CODE && res->data.opera == COMMA_INTERP );

    if ( res->type != OPERA_CODE || res->data.opera != CLOS_BRACKET_INTERP )
    {
        printlg( "Error: %zu line, missing closing bracket.\n\n", res->line );
        abort();
    }
    return res->right;
}


static node_t*
get_Main ( legend_man_t* man, node_t* curr )
{
    assert( man );
    assert( curr );

    node_t* res = curr->right;
    node_t* free = curr;

    if ( res && res->type == OPERA_CODE && res->data.opera == OPEN_BODY_INTERP )
    {
        upd_free_elem;
        res = get_Body( man, res );
        return res;
    }
    else
    {
        printlg( "Error in %zu line: missing main func.\n\n", curr->line );
        abort();
    }

    return res;
}


static node_t*
get_Function ( legend_man_t* man, node_t* curr )
{
    assert( man );
    assert( curr );

    node_t* res = curr->right;
    node_t* free = curr;

    if ( curr->type == VARIA_CODE )
    {
        curr->type = FUNC_CODE;

        if ( res->type == OPERA_CODE && res->data.opera == OPEN_BRACKET_INTERP )
        {
            upd_free_elem;
            res = get_Params( man, res );
        }
        if ( res->type == OPERA_CODE && res->data.opera == OPEN_BODY_INTERP )
        {
            upd_free_elem;
            res = get_Body( man, res );
        }
        else
        {
            printlg( "Error: missing body function in %zu line.\n\n", res->line );
            abort();
        }
        return res;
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
        res = res->right;
        upd_free_elem;

        res = get_Function( man, res );
    }

    if ( res->type == OPERA_CODE &&
         res->data.opera == MAIN_INTERP )
    {
        upd_free_elem;
        res = get_Main( man, res );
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
    get_G( man );
    //TODO mb implement asm inline


    return Success_leg;
}
