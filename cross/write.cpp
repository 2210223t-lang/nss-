#include <stdio.h>
#include <assert.h>

#include "cross.h"
#include "util.h"


static void
write_data ( legend_man_t* man, FILE* out, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return;

    assert( man );
    assert( out );

    fprintf( out, "%c", curr->type );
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
    if ( !man || man->stat != Success_Legend )
        return;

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
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    assert( man );

    FILE* out = fopend( "code/cross.txt", "w" );
    if ( !out )
        return Error_leg;

    write_elem( man, out, man->code.top );

    fclosed( out, "code/cross.txt" );

    return Success_Legend;
}
