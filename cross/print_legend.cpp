#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "cross.h"
#include "legend_config.h"


static const terminal_word words[] = {
{ "gayneth",                    PLUS_INTERP },
{ "forfeyteth",                 MINUS_INTERP },
{ "multiplyed",                 MUL_INTERP },
{ "deuyded",                    DIV_INTERP },
{ "-|==>",                      MORE_INTERP },
{ "<==|-",                      LESS_INTERP },
{ "equall",                     EQUAL_INTERP },
{ "wythin",                     OPEN_BRACKET_INTERP },
{ "beyonde",                    CLOS_BRACKET_INTERP },
{ "Begynneth",                  OPEN_BODY_INTERP },
{ "Thus passed the yeres",      THUS_INTERP },
{ ".",                          END_STATEMENT_INTERP },
{ "Beholde",                    VARIABLE_INTERP },
{ "receyveth the blessyng of",  ASSIGN_INTERP },
{ "legende",                    MAIN_INTERP },
{ "chapytre",                   FUNCTION_INTERP },
{ "Offre trybute",              RETURN_INTERP },
{ "herken",                     INPUT_INTERP },
{ "Lette the mynstrel synge",   PRINT_INTERP },
{ "Yf",                         IF_INTERP },
{ "Whyle",                      WHILE_INTERP },
{ "Thurghout",                  FOR_INTERP },
{ nullptr,                      UNKNOWN_INTERP }
};


static bool
print_node ( const legend_man_t* man, FILE* out, const node_t* curr, unsigned char* declared );


static bool
print_word ( FILE* out, opera_codes_e code )
{
    assert( out );

    for ( size_t i = 0; words[i].label; i++ )
    {
        if ( words[i].code != code )
            continue;

        fputs( words[i].label, out );

        switch ( code )
        {
            case END_STATEMENT_INTERP:
            case OPEN_BODY_INTERP:
            case THUS_INTERP:
                fputs( "\n\n", out );
                break;

            default:
                break;
        }
        return true;
    }
    return false;
}


static bool
is_op ( const node_t* node, opera_codes_e code )
{
    return node && node->type == OPERA_CODE && node->data.opera == code;
}


static bool
print_args ( const legend_man_t* man, FILE* out, const node_t* list, unsigned char* declared, bool parameters )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    if ( !is_op( list, OPEN_BRACKET_INTERP ) )
        return false;

    fputs( " within", out );
    const char* separator = " ";

    while ( list && list->left )
    {
        const node_t* arg = list->left;
        fputs( separator, out );

        if ( !print_node( man, out, arg, declared ) )
            return false;

        if ( parameters )
        {
            if ( arg->type != VARIA_CODE )
                return false;
            declared[arg->data.varia] = 1;
        }

        separator = ", ";
        list = is_op( list->right, COMMA_INTERP ) ? list->right : NULL;
    }

    fputs( " beyond", out );
    return true;
}


static bool
print_block ( const legend_man_t* man, FILE* out, const node_t* body,
              unsigned char* declared )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    return print_word( out, OPEN_BODY_INTERP ) &&
           print_node( man, out, body, declared ) &&
           print_word( out, THUS_INTERP );
}


static bool
print_opera ( const legend_man_t* man, const node_t* curr, FILE* out, unsigned char* declared )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    switch ( curr->data.opera )
    {
        case ROOT_INTERP:
            if ( curr->left && curr->left->type != FUNC_CODE &&
                 !is_op( curr->left, MAIN_INTERP ) )
            {
                fputs( "legend\n", out );
                return print_block( man, out, curr->left, declared );
            }
            return print_node( man, out, curr->left, declared ) &&
                   print_node( man, out, curr->right, declared );

        case COMMA_INTERP:
            if ( !print_node( man, out, curr->left, declared ) )
                return false;
            if ( curr->left && curr->left->type == CALL_CODE &&
                 !print_word( out, END_STATEMENT_INTERP ) )
                return false;
            return print_node( man, out, curr->right, declared );

        case MAIN_INTERP:
            memset( declared, 0, man->var_count );
            fputs( "legend\n", out );
            return print_block( man, out, curr->left, declared );

        case ASSIGN_INTERP:
        {
            const node_t* var = curr->left;
            if ( !var || var->type != VARIA_CODE || var->data.varia >= man->var_count )
                return false;

            if ( !declared[var->data.varia] )
            {
                fputs( "Behold ", out );
                declared[var->data.varia] = 1;
            }

            if ( !print_node( man, out, var, declared ) )
                return false;
            fputs( " receives the blessing of ", out );

            return print_node( man, out, curr->right, declared ) &&
                   print_word( out, END_STATEMENT_INTERP );
        }

        case RETURN_INTERP:
        case INPUT_INTERP:
        case PRINT_INTERP:
            if ( !print_word( out, curr->data.opera ) )
                return false;
            fputc( ' ', out );
            return print_node( man, out, curr->left, declared ) &&
                   print_word( out, END_STATEMENT_INTERP );

        case FOR_INTERP:
        case IF_INTERP:
        case WHILE_INTERP:
            if ( !print_word( out, curr->data.opera ) )
                return false;

            if ( curr->data.opera == FOR_INTERP )
                fputs( " within ", out );
            else
                fputc( ' ', out );

            if ( !print_node( man, out, curr->left, declared ) )
                return false;
            if ( curr->data.opera == FOR_INTERP )
                fputs( " beyond", out );

            fputc( '\n', out );
            return print_block( man, out, curr->right, declared );

        case PLUS_INTERP:
        case MINUS_INTERP:
        case MUL_INTERP:
        case DIV_INTERP:
        case MORE_INTERP:
        case LESS_INTERP:
        case EQUAL_INTERP:
            fputs( "within ", out );
            if ( !print_node( man, out, curr->left, declared ) )
                return false;
            fputc( ' ', out );
            if ( !print_word( out, curr->data.opera ) )
                return false;
            fputc( ' ', out );
            return print_node( man, out, curr->right, declared ) &&
                   fputs( " beyond", out ) != EOF;

        default:
            return false;
    }
}


static bool
print_node ( const legend_man_t* man, FILE* out, const node_t* curr, unsigned char* declared )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    if ( !curr )
        return true;

    switch ( curr->type )
    {
        case KONST_CODE:
            return fprintf( out, "%g", curr->data.konst ) >= 0;

        case VARIA_CODE:
        case CALL_CODE:
        case FUNC_CODE:
        {
            if ( curr->data.varia >= man->var_count )
                return false;

            const char* name = man->variables[ curr->data.varia ].label;
            if ( !name )
                return false;

            if ( curr->type == VARIA_CODE )
                return fputs( name, out ) != EOF;

            if ( curr->type == CALL_CODE )
                return fputs( name, out ) != EOF &&
                       print_args( man, out, curr->right, declared, false );

            memset( declared, 0, man->var_count );
            fprintf( out, "chapter %s", name );

            const node_t* body = curr->left;
            if ( is_op( curr->left, OPEN_BRACKET_INTERP ) )
            {
                if ( !print_args( man, out, curr->left, declared, true ) )
                    return false;

                body = curr->right ? curr->right->left : NULL;
            }

            fputc( '\n', out );
            return print_block( man, out, body, declared );
        }

        case OPERA_CODE:
            return print_opera( man, curr, out, declared );

        default:
            return false;
    }

}

Errors_legend
print_legend ( const legend_man_t* man, FILE* out )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    if ( !man || !out || !man->code.top )
        return Error_leg;

    unsigned char* declared = ( unsigned char* ) calloc( man->var_count, sizeof( *declared ) );
    if ( !declared )
        return Error_leg;

    print_node( man, out, man->code.top, declared );
    fputs( "$\n", out );

    free( declared );
    return Success_Legend;
}
