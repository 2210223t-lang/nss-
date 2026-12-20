#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cross.h"
#include "mmu.h"
#include "mmu_essentials.h"
#include "util.h"

// Leave the opening parenthesis of the left child in the stream.
static char*
read_value_text ( FILE* in )
{
    size_t size = 0;
    size_t capacity = 32;
    char* value_text = (char*) malloc( capacity );
    if ( !value_text )
        return NULL;

    int ch = fgetc( in );
    while ( ch != '(' && ch != EOF && ch != ')' && ch != '\0' )
    {
        if ( size == capacity - 1 )
        {
            if ( capacity > SIZE_MAX / 2 )
                break;

            char* resized = (char*) realloc( value_text, capacity * 2 );
            if ( !resized )
                break;

            value_text = resized;
            capacity *= 2;
        }
        value_text[size++] = (char) ch;
        ch = fgetc( in );
    }

    if ( ch != '(' || !size || ungetc( ch, in ) == EOF )
    {
        free( value_text );
        return NULL;
    }

    value_text[size] = '\0';
    return value_text;
}


// On success, the table owns the string or releases a duplicate.
static bool
intern_name ( legend_man_t* man, char* name, node_data_t* data )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    for ( size_t index = 0; index < man->var_count; index++ )
    {
        if ( strcmp( man->variables[index].label, name ) == 0 )
        {
            data->varia = index;
            free( name );
            return true;
        }
    }

    if ( man->var_count == man->var_size )
    {
        if ( man->var_size > SIZE_MAX / sizeof( *man->variables ) / 2 )
            return false;

        size_t capacity = man->var_size * 2;
        variable_man_t* resized = (variable_man_t*)
            realloc( man->variables, capacity * sizeof( *man->variables ) );
        if ( !resized )
            return false;

        man->variables = resized;
        man->var_size = capacity;
    }

    variable_man_t* entry = &man->variables[man->var_count];
    entry->label = name;
    entry->last_init = 0;
    entry->code = 0;
    data->varia = man->var_count++;
    return true;
}


static bool
read_node_data ( legend_man_t* man, FILE* in, int type, node_data_t* data )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    char* value_text = read_value_text( in );
    if ( !value_text )
        return false;

    if ( type == CALL_CODE || type == FUNC_CODE || type == VARIA_CODE )
    {
        if ( intern_name( man, value_text, data ) )
            return true;

        free( value_text );
        return false;
    }

    char* end = NULL;
    bool valid = false;
    if ( type == KONST_CODE )
    {
        data->konst = strtod( value_text, &end );
        valid = end != value_text && *end == '\0';
        if ( valid && isinf( data->konst ) )
        {
            const char* magnitude = value_text;
            if ( *magnitude == '-' || *magnitude == '+' )
                magnitude++;
            valid = strcmp( magnitude, "inf" ) == 0 ||
                    strcmp( magnitude, "infinity" ) == 0;
        }
    }
    else if ( type == OPERA_CODE || type == SENT_CODE )
    {
        long opera = strtol( value_text, &end, 10 );
        valid = end != value_text && *end == '\0' &&
                opera >= ROOT_INTERP && opera < TOKEN_COUNT_INTERP;
        if ( valid )
            data->opera = (opera_codes_e) opera;
    }

    free( value_text );
    return valid;
}


static bool
read_elem ( legend_man_t* man, FILE* in, node_t** node )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    if ( fgetc( in ) != '(' )
        return false;

    int type = fgetc( in );
    if ( type == ')' )
    {
        *node = NULL;
        return true;
    }

    node_data_t data = {};
    if ( !read_node_data( man, in, type, &data ) )
        return false;

    node_t* left = NULL;
    node_t* right = NULL;
    if ( !read_elem( man, in, &left ) || !read_elem( man, in, &right ) ||
         fgetc( in ) != ')' )
        return false;

    *node = Newnode( man, type, data, left, right );
    if ( !*node )
        return false;

    (*node)->line = 0;
    man->code.quantity++;
    return true;
}


static void
clean_ast ( legend_man_t* man )
{
    for ( size_t index = 0; index < man->var_count; index++ )
        free( man->variables[index].label );
    free( man->variables );

    if ( man->mmu.area )
        destr_mmu( man );
}


Errors_legend
read ( legend_man_t* man, const char* filename )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    int c = 0;
    if ( !man || !filename )
        return Error_leg;

    FILE* in = fopend( filename, "r" );
    if ( !in )
        return Error_leg;

    legend_man_t loaded = {};
    init_mmu( &loaded );
    read_elem( &loaded, in, &loaded.code.top );

    do {
        c = fgetc( in );
    } while ( c == ' ' || c == '\n' );

    clean_ast( man );
    man->code = loaded.code;
    man->mmu = loaded.mmu;
    man->variables = loaded.variables;
    man->var_count = loaded.var_count;
    man->var_size = loaded.var_size;
    man->func_id = 0;
    return Success_Legend;
}
