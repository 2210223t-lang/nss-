#include <cstddef>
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


static Errors_legend get_G     ( legend_man_t* man );
static node_t* get_Function    ( legend_man_t* man, node_t* curr );
static node_t* get_Main        ( legend_man_t* man, node_t* curr );
static node_t* get_Params      ( legend_man_t* man, node_t* curr );
static node_t* get_For         ( legend_man_t* man, node_t* curr );
static node_t* get_While       ( legend_man_t* man, node_t* curr );
static node_t* get_If          ( legend_man_t* man, node_t* curr );
static node_t* cal_Function    ( legend_man_t* man, node_t* curr );
static node_t* get_Condition   ( legend_man_t* man, node_t* curr );
static node_t* get_Params_call ( legend_man_t* man, node_t* curr );
static node_t* get_Stream      ( legend_man_t* man, node_t* curr );
static node_t* get_Var         ( legend_man_t* man, node_t* curr, node_t** end );
static node_t* get_Body        ( legend_man_t* man, node_t* curr, node_t** end );
static node_t* get_Formula     ( legend_man_t* man, node_t* curr, node_t** end );
static node_t* get_Statement   ( legend_man_t* man, node_t* curr, node_t** stmt );

//=================Formula parsing============
static node_t*
get_e ( legend_man_t* man, node_t** curr );


static node_t*
get_p ( legend_man_t* man, node_t** curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    node_t* res = *curr;

    checka( res, "Expected expression.\n\n" );

    if ( res->type == OPERA_CODE && res->data.opera == OPEN_BRACKET_INTERP )
    {
        res = res->right;
        node_t* val = get_e( man, &res );

        checka( res && res->type == OPERA_CODE &&
                res->data.opera == CLOS_BRACKET_INTERP,
                "Missing closing bracket.\n\n" );

        *curr = res->right;
        return val;
    }

    if ( res->type == VARIA_CODE && res->right && res->right->type == OPERA_CODE &&
         res->right->data.opera == OPEN_BRACKET_INTERP )
    {
        *curr = cal_Function( man, res );
        return res;
    }

    checka( res->type == KONST_CODE || ( res->type == VARIA_CODE &&
            man->func_id == man->variables[ res->data.varia ].last_init ),
            "Expected a number, variable or expression.\n\n" );

    *curr = res->right;
    res->right = NULL;
    return res;
}


static node_t*
get_pow ( legend_man_t* man, node_t** curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    node_t* res = *curr;
    node_t* val = get_p( man, &res );

    if ( res && res->type == OPERA_CODE && res->data.opera == POW_INTERP )
    {
        node_t* opera = res;
        res = res->right;

        opera->left = val;
        opera->right = get_pow( man, &res );
        val = opera;
    }
    *curr = res;
    return val;
}


static node_t*
get_t ( legend_man_t* man, node_t** curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    node_t* res = *curr;
    node_t* val = get_pow( man, &res );

    while ( res && res->type == OPERA_CODE &&
          ( res->data.opera == MUL_INTERP || res->data.opera == DIV_INTERP ) )
    {
        node_t* opera = res;
        res = res->right;

        opera->left = val;
        opera->right = get_pow( man, &res );
        val = opera;
    }

    *curr = res;
    return val;
}


static node_t*
get_e ( legend_man_t* man, node_t** curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    node_t* res = *curr;
    node_t* val = get_t( man, &res );

    while ( res && res->type == OPERA_CODE &&
            ( res->data.opera == PLUS_INTERP || res->data.opera == MINUS_INTERP ) )
    {
        node_t* opera = res;
        res = res->right;

        opera->left = val;
        opera->right = get_t( man, &res );
        val = opera;
    }

    *curr = res;
    return val;
}


static node_t*
get_Formula ( legend_man_t* man, node_t* curr, node_t** end )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( end );

    node_t* res = curr;
    node_t* val = get_e( man, &res );

    *end = res;
    return val;
}
//================================================
static node_t*
get_Stream ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* res = curr->right;
    checka ( res, "Error: statement ended way too early.\n" );
    res = res->right;

    curr->left = curr->right;
    curr->right = nullptr;
    curr->left->right = nullptr;

    checka ( curr->left->type == VARIA_CODE || curr->left->type == KONST_CODE, "Expected variable" );

    checka( res && res->type == OPERA_CODE && res->data.opera == END_STATEMENT_INTERP,
            "Expected end of the statement.\n\n" );

    return res->right;
}


static node_t*
get_Params_call ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* res = curr;
    node_t* free = curr;
    node_t* temp = nullptr;

    checka( curr->type == OPERA_CODE && curr->data.opera == OPEN_BRACKET_INTERP, "Expected opening bracket.\n\n" );

    if ( curr->right && curr->right->type == OPERA_CODE && curr->right->data.opera == CLOS_BRACKET_INTERP )
        return curr->right->right;

    do {
        res = get_Formula( man, res->right, &temp );
        upd_free_elem;

        res = temp;
    } while ( res && res->type == OPERA_CODE && res->data.opera == COMMA_INTERP );

    if ( !res || res->type != OPERA_CODE || res->data.opera != CLOS_BRACKET_INTERP )
    {
        printlg( "Error: %zu line, missing closing bracket.\n\n", res ? res->line : curr->line );
        man->stat = Error_leg;
        return nullptr;
    }
    return res->right;
}


static node_t*
cal_Function ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* res = curr;

    res->type = CALL_CODE;

    res = get_Params_call( man, res->right );
    return res;
}


static node_t*
get_Var ( legend_man_t* man, node_t* curr, node_t** end )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* back = curr;
    int declaration = curr->type == OPERA_CODE && curr->data.opera == VARIABLE_INTERP;

    node_t* res = declaration ? curr->right : curr;
    checkp( res && res->type == VARIA_CODE, "Expected variable.\n\n" );
    man->variables[ res->data.opera ].code = KNIGHT_CODE;
    size_t last_init = man->variables[ res->data.varia ].last_init;

    if ( declaration )
        checkp( last_init != man->func_id, "Variable was already initialized.\n\n" );
    else
        checkp( last_init == man->func_id, "Variable wasn't initialized.\n\n" );

    node_t* temp = res->right;
    checkp( temp && temp->type == OPERA_CODE && temp->data.opera == ASSIGN_INTERP, "Expected assignment.\n\n" );

    temp->left = res;
    res->right = nullptr;
    temp->right = get_Formula( man, temp->right, &res );

    checkp( res && res->type == OPERA_CODE && res->data.opera == END_STATEMENT_INTERP, "Expected end of the statement.\n\n" );

    if ( back->type == OPERA_CODE && back->data.opera == VARIABLE_INTERP )
        man->variables[ temp->left->data.varia ].last_init = man->func_id;

    *end = res->right;
    return temp;
}


static node_t*
get_Condition ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* res = curr->right;
    node_t* temp = nullptr;
    node_t* free = curr;

    checka( ( res->type == OPERA_CODE && res->data.opera == OPEN_BRACKET_INTERP ), "Missing opening bracket.\n\n" );
    //========Left part=========
    res = res->right;
    temp = get_Formula( man, res, &res );
    //==========Operator========
    free->left = res;
    checka( res->type == OPERA_CODE && ( res->data.opera == MORE_INTERP ||
            res->data.opera == LESS_INTERP || res->data.opera == EQUAL_INTERP ), "Incorrect while-formula.\n\n" );
    //========Right part=========
    free->left->left = temp;
    res = res->right;
    free->left->right = get_Formula( man, res, &res );

    checka( ( res->type == OPERA_CODE && res->data.opera == CLOS_BRACKET_INTERP ), "Missing closing bracket.\n\n" );

    return res->right;
}


static node_t*
get_Condition_loop ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* free = curr;
    node_t* res = curr->right;
    node_t* temp = nullptr;

    //=============Condition===============
    res = get_Condition( man, curr );

    //===============Body==================

    free->right = get_Body( man, res, &res );

    return res;
}


static node_t*
get_For ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* res = curr->right;
    node_t* free = curr;

    //=============Argument===========
    checka( ( res->type == OPERA_CODE && res->data.opera == OPEN_BRACKET_INTERP ), "Missing opening bracket.\n\n" );

    res = res->right;
    free->left = get_Formula( man, res, &res );

    checka( ( res->type == OPERA_CODE && res->data.opera == CLOS_BRACKET_INTERP ), "Missing closing bracket.\n\n" );

    res = res->right;
    //===============Body===========

    free->right = get_Body( man, res, &res );
    return res;
}


static node_t*
get_Statement ( legend_man_t* man, node_t* curr, node_t** stmt )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );
    assert( stmt );

    node_t* res = curr;
    *stmt = curr;

    switch ( curr->type )
    {
        case VARIA_CODE:
            if ( curr->right && curr->right->type == OPERA_CODE &&
                 curr->right->data.opera == OPEN_BRACKET_INTERP )
                {
                    res = cal_Function( man, curr );
                    checka( res && res->type == OPERA_CODE && res->data.opera == END_STATEMENT_INTERP,
                            "Expected '.' after function call.\n\n" );
                    res = res->right;
                }
            else
                *stmt = get_Var( man, curr, &res );
            break;

        case OPERA_CODE:
            switch ( curr->data.opera )
            {
                case IF_INTERP:
                case WHILE_INTERP:      res = get_Condition_loop( man, curr ); break;
                case INPUT_INTERP:
                case PRINT_INTERP:      res = get_Stream( man, curr );         break;
                case FOR_INTERP:        res = get_For( man, curr );            break;
                case VARIABLE_INTERP: *stmt = get_Var( man, curr, &res );      break;
                default:
                    checka( false, "Unexpected operator at start of statement.\n\n" );
            }
            break;

        default:
            checka( false, "Expected a statement.\n\n" );
    }

    checka( *stmt, "Invalid statement.\n\n" );
    return res;
}


static node_t*
get_Body ( legend_man_t* man, node_t* curr, node_t** end )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );
    assert( end );

    node_t* res = curr;
    node_t* body = nullptr;
    node_t** free = &body;

    checka( res->type == OPERA_CODE && res->data.opera == OPEN_BODY_INTERP,
            "Expected opening bracket.\n\n" );

    res = res->right;

    while ( res && ( res->type != OPERA_CODE || ( res->data.opera != THUS_INTERP &&
                                                  res->data.opera != RETURN_INTERP ) ) )
    {
        *free = Newnode( man, OPERA_CODE, ( node_data_t ){ .opera = COMMA_INTERP }, NULL, NULL );
        checka( *free, "Failed to allocate body node.\n\n" );

        res = get_Statement( man, res, &( *free )->left );
        free = &( *free )->right;
    }

    if ( !res )
    {
        res = curr;
        checka( false, "Missing closing body bracket.\n\n" );
    }

    if ( res->type == OPERA_CODE && res->data.opera == RETURN_INTERP )
    {
        node_t* ret = res;
        ret->left = get_Formula( man, res->right, &res );
        ret->right = nullptr;
        checka ( res && res->type == OPERA_CODE && res->data.opera == END_STATEMENT_INTERP,
                 "Expected end of the statement.\n\n" );
        res = res->right;

        *free = Newnode( man, OPERA_CODE, { .opera = COMMA_INTERP }, ret, nullptr );
    }

    checka( res && res->type == OPERA_CODE && res->data.opera == THUS_INTERP, "Expected bracket.\n\n" );

    *end = res->right;
    return body;
}


static node_t*
get_Params ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* res = curr;
    node_t* free = curr;

    checka( curr->type == OPERA_CODE && curr->data.opera == OPEN_BRACKET_INTERP, "Expected opening bracket.\n\n" );

    if ( curr->right && curr->right->type == OPERA_CODE && curr->right->data.opera == CLOS_BRACKET_INTERP )
        return curr->right->right;

    do {
        res = res->right;
        upd_free_elem;

        if ( res->type != VARIA_CODE )
        {
            printlg( "Error: %zu line: missing expected variable.\n\n", res->line );
            man->stat = Error_leg;
            return nullptr;
        }
        man->variables[ res->data.varia ].last_init = man->func_id;
        res = res->right;
    } while ( res->type == OPERA_CODE && res->data.opera == COMMA_INTERP );

    if ( res->type != OPERA_CODE || res->data.opera != CLOS_BRACKET_INTERP )
    {
        printlg( "Error: %zu line, missing closing bracket.\n\n", res->line );
        man->stat = Error_leg;
        return nullptr;
    }
    return res->right;
}


static node_t*
get_Main ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* res = curr->right;
    node_t* free = curr;

    free->left = get_Body( man, res, &res );
    free->right = nullptr;
    return res;
}


static node_t*
get_Function ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );
    assert( curr );

    node_t* res = curr->right;
    node_t* free = curr;
    node_t* temp = nullptr;

    if ( curr->type == VARIA_CODE )
    {
        curr->type = FUNC_CODE;
        // man->variables[ curr->data.opera ].code = FUNCTION_CODE;

        if ( res->type == OPERA_CODE && res->data.opera == OPEN_BRACKET_INTERP )
        {
            upd_free_elem;
            res = get_Params( man, res );
        }
        if ( res->type == OPERA_CODE && res->data.opera == OPEN_BODY_INTERP )
        {
            res = get_Body( man, res, &temp );
            upd_free_elem;
            free->right = nullptr;
            res = temp;

        }
        else
        {
            printlg( "Error: missing body function in %zu line.\n\n", res->line );
            man->stat = Error_leg;
            return nullptr;
        }
        return res;
    }
    else
    {
        printlg( "Error: incorrect formula in %zu line.\n\n", curr->line );
        man->stat = Error_leg;
        return nullptr;
    }
}


static Errors_legend
get_G ( legend_man_t* man )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    assert( man );

    node_t* free = man->code.top;
    node_t* res = free->right;
    free->right = nullptr;

    while ( res->type == OPERA_CODE &&
            res->data.opera == FUNCTION_INTERP )
    {
        man->func_id++;
        res = res->right;
        upd_free_elem;

        res = get_Function( man, res );
    }

    if ( res->type == OPERA_CODE &&
         res->data.opera == MAIN_INTERP )
    {
        man->func_id++;
        upd_free_elem;
        res = get_Main( man, res );
    }
    else
    {
        printlg( "Error: legend." );//TODO add better, mb legend-related logging
        return Error_leg;
    }
    return Success_Legend;
}

Errors_legend
range_code ( legend_man_t* man )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    assert( man );

    node_t* curr = man->code.top;
    return get_G( man );
    //TODO mb implement asm inline
}
