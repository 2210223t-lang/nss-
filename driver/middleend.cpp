#include <assert.h>
#include <stdint.h>
#include <math.h>

#include "legend_config.h"


bool
calc_func ( const node_t* curr, double* result )
{
    assert( curr );
    assert( result );

    if ( curr->type != OPERA_CODE || !curr->left || curr->left->type != KONST_CODE )
        return false;

    double left = curr->left->data.konst;

    switch ( curr->data.opera )
    {
        case SIN_INTERP:
        case COS_INTERP:
        case TAN_INTERP:
        case LN_INTERP:
            if ( curr->right )
                return false;
            switch ( curr->data.opera )
            {
                case SIN_INTERP: *result = sin( left ); break;
                case COS_INTERP: *result = cos( left ); break;
                case TAN_INTERP: *result = tan( left ); break;
                default:
                    if ( left <= 0 )
                        return false;
                    *result = log( left );
                    break;
            }
            return isfinite( *result );

        default:
            break;
    }

    if ( !curr->right || curr->right->type != KONST_CODE )
        return false;

    double right = curr->right->data.konst;

    switch ( curr->data.opera )
    {
        case PLUS_INTERP:  *result = left + right; break;
        case MINUS_INTERP: *result = left - right; break;
        case MUL_INTERP:   *result = left * right; break;
        case DIV_INTERP:
            if ( right == 0 )
                return false;
            *result = left / right;
            break;
        case POW_INTERP: *result = pow( left, right ); break;
        default: return false;
    }

    return isfinite( *result );
}


size_t
count_order ( const node_t* curr, size_t* quantity )
{
    if ( !curr )
        return 0;

    ( *quantity )++;
    size_t left = curr->left ? 1 + count_order( curr->left, quantity ) : 0;
    size_t right = curr->right ? 1 + count_order( curr->right, quantity ) : 0;

    return left > right ? left : right;
}


bool
input_func ( const node_t* curr, uint64_t variable, double val, double* result )
{
    if ( !curr || !result )
        return false;

    if ( curr->type == KONST_CODE )
    {
        *result = curr->data.konst;
        return true;
    }

    if ( curr->type == VARIA_CODE )
    {
        if ( curr->data.varia != variable )
            return false;
        *result = val;
        return true;
    }

    if ( curr->type != OPERA_CODE )
        return false;

    node_t left = {};
    node_t right = {};
    node_t op = *curr;

    left.type = KONST_CODE;
    right.type = KONST_CODE;

    if ( !input_func( curr->left, variable, val, &left.data.konst ) )
        return false;
    if ( curr->right && !input_func( curr->right, variable, val, &right.data.konst ) )
        return false;

    op.left = &left;
    op.right = curr->right ? &right : nullptr;

    return calc_func( &op, result );
}


Errors_legend
simplify_func ( node_t* curr )
{
    if ( !curr )
        return Success_Legend;

    simplify_func( curr->left );
    simplify_func( curr->right );

    double value = 0;
    if ( calc_func( curr, &value ) )
    {
        curr->type = KONST_CODE;
        curr->data.konst = value;
        curr->left = nullptr;
        curr->right = nullptr;
    }

    return Success_Legend;
}
