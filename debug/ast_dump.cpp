#include <stdio.h>
#include <stdlib.h>

#include "legend_config.h"


static void
write_dot_text ( FILE* out, const char* text )
{
    while ( *text )
    {
        if ( *text == '"' || *text == '\\' )
            fputc( '\\', out );

        if ( *text == '\n' )
            fputs( "\\n", out );
        else if ( *text != '\r' )
            fputc( *text, out );

        text++;
    }
}


static void
write_ast_label ( FILE* out, const legend_man_t* man, const node_t* node )
{
    if ( node->type == KONST_CODE )
        fprintf( out, "%.15g", node->data.konst );
    else if ( node->type == VARIA_CODE || node->type == FUNC_CODE )
    {
        if ( node->type == FUNC_CODE )
            fputs( "chapter ", out );

        if ( man->variables && node->data.varia < man->var_count &&
             man->variables[ node->data.varia ].label )
            write_dot_text( out, man->variables[ node->data.varia ].label );
        else
            fprintf( out, "name #%llu", (unsigned long long) node->data.varia );
    }
    else if ( node->type == OPERA_CODE )
    {
        switch ( node->data.opera )
        {
            case ROOT_INTERP:         fputs( "root", out ); break;
            case MAIN_INTERP:         fputs( "legend", out ); break;
            case FUNCTION_INTERP:     fputs( "chapter", out ); break;
            case COMMA_INTERP:        fputs( ",", out ); break;
            case OPEN_BRACKET_INTERP: fputs( "within", out ); break;
            case OPEN_BODY_INTERP:    fputs( "Begins", out ); break;
            case VARIABLE_INTERP:     fputs( "Behold", out ); break;
            case ASSIGN_INTERP:       fputs( "=", out ); break;
            case PLUS_INTERP:         fputs( "+", out ); break;
            case MINUS_INTERP:        fputs( "-", out ); break;
            case MUL_INTERP:          fputs( "*", out ); break;
            case DIV_INTERP:          fputs( "/", out ); break;
            case POW_INTERP:          fputs( "^", out ); break;
            case LESS_INTERP:         fputs( "<", out ); break;
            case MORE_INTERP:         fputs( ">", out ); break;
            case EQUAL_INTERP:        fputs( "==", out ); break;
            case NOT_EQUAL_INTERP:    fputs( "!=", out ); break;
            case IF_INTERP:           fputs( "if", out ); break;
            case WHILE_INTERP:        fputs( "while", out ); break;
            case FOR_INTERP:          fputs( "for", out ); break;
            case RETURN_INTERP:       fputs( "return", out ); break;
            default:                  fprintf( out, "operator %d", (int) node->data.opera );
        }
    }
    else
        fprintf( out, "node type %d", node->type );
}


// Visit each node once, including when a link points back into the tree.
Errors_legend
dump_ast_dot ( const legend_man_t* man, const char* filename )
{
    if ( !man || !man->code.top || !filename )
        return Error_leg;

    size_t count = 1;
    size_t capacity = 16;
    const node_t** nodes = (const node_t**) malloc( capacity * sizeof( *nodes ) );
    if ( !nodes )
        return Error_leg;

    FILE* out = fopen( filename, "w" );
    if ( !out )
    {
        free( nodes );
        return Error_leg;
    }

    nodes[0] = man->code.top;
    fputs( "digraph AST {\n", out );

    for ( size_t index = 0; index < count; index++ )
    {
        const node_t* node = nodes[index];
        fprintf( out, "  n%zu [label=\"", index );
        write_ast_label( out, man, node );
        fputs( "\"];\n", out );

        const node_t* children[] = { node->left, node->right };
        const char* labels[] = { "left", "right" };

        for ( size_t side = 0; side < 2; side++ )
        {
            if ( !children[side] )
                continue;

            size_t child = 0;
            while ( child < count && nodes[child] != children[side] )
                child++;

            if ( child == count )
            {
                if ( count == capacity )
                {
                    const node_t** resized =
                        (const node_t**) realloc( nodes, 2 * capacity * sizeof( *nodes ) );
                    if ( !resized )
                    {
                        fclose( out );
                        free( nodes );
                        return Error_leg;
                    }
                    nodes = resized;
                    capacity *= 2;
                }
                nodes[count++] = children[side];
            }

            fprintf( out, "  n%zu -> n%zu [label=\"%s\"];\n", index, child, labels[side] );
        }
    }

    fputs( "}\n", out );
    int write_failed = ferror( out );
    int close_failed = fclose( out );
    free( nodes );

    return write_failed || close_failed ? Error_leg : Success_leg;
}
