#include <stdio.h>
#include <assert.h>

#include "cross.h"



static void
write_data ( legend_man_t* man, FILE* out, node_t* curr )
{
    assert( man );
    assert( out );

    fprintf( out, "(%c", curr->type );
    if ( curr->type == CALL_CODE ||
         curr->type == FUNC_CODE ||
         curr->type == VARIA_CODE )
    {
        fprintf( out, "%s", man->variables[ curr->data.varia ].label );
    }
    else if ( curr->type == KONST_CODE )
    {
        fprintf( out, "%lf", curr->data.konst );
    }
    else
        fprintf( out, "%d", curr->data.opera );
}


static void
write_elem( legend_man_t* man, FILE* out, node_t* curr )
{
    assert( man );
    assert( out );

    fprintf( out, "(" );
    if ( curr )
    {
        write_data( man, out, curr );
        write_elem( man, out, curr->left );
        write_elem( man, out, curr->right );
    }
    fprintf( out, ")" );
}


Errors_legend
write ( legend_man_t* man )
{
    assert( man );

    FILE* out = fopen( "cross.txt", "wb" );
    if ( !out )
        return Error_leg;

    write_elem( man, out, man->code.top );
    int failed = ferror( out );
    if ( fclose( out ) != 0 )
        return Error_leg;
    return failed ? Error_leg : Success_leg;
}
