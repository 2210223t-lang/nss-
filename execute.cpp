#include <stdio.h>
#include <assert.h>


char* s = nullptr;
char* c = nullptr;



double get_e ( void );


double get_n ( void )
{
    double val = 0;
    bool was_dot = false;

    while ( '0' <= *c && *c <= '9' )
    {
        val = *c - '0' + val * 10;
        c++;
    }
    return val;
}


double get_p ( void )
{
    if ( *c == '(' )
    {
        c++;
        double val = get_e();
        assert( *c == ')' );
        c++;
        return val;
    }
    else
        return get_n();
}


double get_t ( void )
{
    double val = get_p();

    while ( *c == '*' || *c == '/' )
    {
        char *backup = c;
        c++;

        if ( *backup == '*' )
            val *= get_p();
        else
            val /= get_p();
    }
    return val;
}


double get_e ( void )
{
    double val = 0;

    val = get_t();

    while ( *c == '+' || *c == '-' )
    {
        char *backup = c;
        c++;
        double val2 = get_e();

        if ( *backup == '+' )
            val += val2;
        else
            val -= val2;
    }
    return val;
}


double get_g( char *str )
{
    double val = 0;
    s = str;
    c = str;
    return get_e();
}


int main ()
{
    printf( "%lf", get_g("10*2+5*(20*4+100)+1$" ) );


    return 0;
}
