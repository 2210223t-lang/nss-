#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "legend_config.h"

char* s = nullptr;



node*
get_e ( char** c );


node*
get_n ( char** c )
{
    double val = 0;
    bool was_dot = false;
    uint32_t power = 0;

    if ( **c <= 'z' && **c >= 'a' )
    {
//fixme
    }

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
    return val / pow( 10, power );
}


node*
get_p ( char** c )
{
    if ( **c == '(' )
    {
        c++;
        double val = get_e( c );
        assert( **c == ')' );
        c++;
        return val;
    }
    else
        return get_n( c );
}


node*
get_f ( char** c )
{
//TODO add functions maybe

}


node*
get_t ( char** c )
{
    double val = get_p( c );

    while ( **c == '*' || **c == '/' )
    {
        char *backup = *c;
        ( *c )++;

        if ( *backup == '*' )
            val *= get_p( c );
        else
            val /= get_p( c );
    }
    return val;
}


node*
get_e ( char** c )
{
    double val = get_t( c );

    while ( **c == '+' || **c == '-' )
    {
        char *backup = *c;
        ( *c )++;
        double val2 = get_e( c );

        if ( *backup == '+' )
            val += val2;
        else
            val -= val2;
    }
    return val;
}


node*
get_g ( char *str )
{
    double val = 0;
    s = str;
    char *c = str;
    return get_e( &c );
}


int main ()
{
    s = strdup( "0.232$" );
    c = s;
    printf( "%lf", get_n( ) );

    free( s );
    return 0;
}
