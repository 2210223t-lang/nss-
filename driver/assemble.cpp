#include <assert.h>
#include <stdio.h>
#include <math.h>

#include "legend_config.h"
#include "log.h"
#include "util.h"


static bool
assemble_node ( legend_man_t* man, node_t* curr );


static bool asm_Function ( legend_man_t* man, node_t* curr );
static bool asm_For      ( legend_man_t* man, node_t* curr );
static bool asm_While    ( legend_man_t* man, node_t* curr );
static bool asm_If       ( legend_man_t* man, node_t* curr );
static bool asm_Assign   ( legend_man_t* man, node_t* curr );
static bool asm_Formula  ( legend_man_t* man, node_t* curr );
static bool asm_Return   ( legend_man_t* man, node_t* curr );
static bool asm_Print    ( legend_man_t* man, node_t* curr );
static bool asm_Input    ( legend_man_t* man, node_t* curr );


static int local_list_variable[ 100 ] = {};
static int variable_count = 0;
static size_t count = 1;
static bool in_legend = false;


//============Assembling IO stream===========
static bool
asm_Print ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    node_t* arg = curr->left;

    if ( !asm_Formula( man, curr->left ) )
        return false;

    fputs( "OUT\nPOP\n", man->asm_file );

    return true;
}


static bool
asm_Input ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    node_t* arg = curr->left;

    fprintf( man->asm_file, "IN\n"
                            "POP [ RBP + %d ]\n", local_list_variable[ arg->data.varia ] - 1 );
    return true;
}


//===========================================
static bool
asm_call_handle ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    fprintf( man->asm_file, "#Call_of_func_<%s>\n"
                                "PUSH RBP\n"
                                "PUSH RBX\n",
                 man->variables[ curr->data.varia ].label );

    node_t* arg = curr->right;
    while ( arg && arg->left )
    {
        if ( !asm_Formula( man, arg->left ) )
            return false;
        arg = arg->right;
        if ( !arg || arg->type != OPERA_CODE ||
            arg->data.opera != COMMA_INTERP )
            break;
    }

    fprintf( man->asm_file, "CALL :%s\n\n"
                            "POP RBX\n"
                            "POP RBP\n"
                            "PUSH RAX\n"
                            "#==============\n\n",
             man->variables[ curr->data.varia ].label );

    return true;
}



static bool
asm_Formula ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    size_t offset = 0;

    switch ( curr->type )
    {
        case KONST_CODE:
            fprintf( man->asm_file, "PUSH %lf\n", curr->data.konst );
            break;

        case VARIA_CODE:
            fprintf( man->asm_file, "#---<%s>---\n"
                                    "PUSH [ RBP + %d ]\n",
                     man->variables[ curr->data.varia ].label, local_list_variable[ curr->data.varia ] - 1 );
            break;

        case CALL_CODE:
            if ( !asm_call_handle( man, curr ) )
                return false;
            break;
        case OPERA_CODE:
            asm_Formula( man, curr->left );
            asm_Formula( man, curr->right );
            switch ( curr->data.opera )
            {
                case MUL_INTERP:
                    fprintf( man->asm_file, "MULT\n" );
                    break;
                case DIV_INTERP:
                    fprintf( man->asm_file, "DIV\n" );
                    break;
                case PLUS_INTERP:
                    fprintf( man->asm_file, "ADD\n" );
                    break;
                case MINUS_INTERP:
                    fprintf( man->asm_file, "SUB\n" );
                    break;

                default:
                    printlg( "Error: unknown formula in line %zu.\n", curr->line );
                    man->stat = Error_leg;
                    return Error_leg;
            }
    }
    return true;
}


//================Function frame functions===================
static void
determine_var_code ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return;

    assert( curr );
    assert( man );

    node_t* param = curr->left;
    if ( !param )
        return;

    int slot = ++variable_count;
    local_list_variable[ param->data.varia ] = slot;

    node_t* next = curr->right;
    if ( next && next->type == OPERA_CODE &&
         next->data.opera == COMMA_INTERP )
        determine_var_code( man, next );

    fprintf( man->asm_file, "POP [ RBP + %d ]\n", slot - 1 );
}


static bool
asm_Function ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    bool res = true;
    for ( int i = 0; i < 100; i++ )
        local_list_variable[ i ] = 0;
    variable_count = 0;


    fprintf( man->asm_file, "#Init_of_func_<%s>\n"
                            ":%s\n"
                            "PUSH RBP\n"
                            "PUSH RBX\n"
                            "ADD\n"
                            "POP RBP\n",
             man->variables[ curr->data.varia ].label,
             man->variables[ curr->data.varia ].label );

    determine_var_code( man, curr->left );
    fprintf( man->asm_file, "PUSH %d\n"
                            "POP RBX\n", variable_count );
    res *= assemble_node( man, curr->right );

    fprintf( man->asm_file, "RET\n"
                            "#End_of_<%s>\n\n",
             man->variables[ curr->data.varia ].label );

    return res;
}
//=================================

static bool
asm_For ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    bool result = true;
    size_t back = count++;
    size_t ext = count++;

    fprintf( man->asm_file, "#For_on_line_%zu\n", curr->line );
    result *= asm_Formula( man, curr->left );

    fprintf( man->asm_file, "PUSH 1\n"
                            "SUB\n"
                            ":%zu\n"
                            "PUSH 1\n"
                            "SUB\n"
                            "JMPN :%zu\n", back, ext );

    result *= assemble_node( man, curr->right );

    fprintf( man->asm_file, "JMP :%zu\n"
                            ":%zu\n"
                            "#============\n\n", back, ext );

    return result;
}




static bool
asm_While ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    bool result = true;
    size_t back = count++;

    fprintf( man->asm_file, "#If_on_line_%zu\n", curr->line );

    fprintf( man->asm_file, ":%zu\n", back );

    result *= asm_Formula( man, curr->left->left );
    result *= asm_Formula( man, curr->left->right );
    fprintf( man->asm_file, "SUB\n"
                            "POP\n" );
    size_t temp = count++;
    switch ( curr->left->data.opera )
    {
        case MORE_INTERP:
            fprintf( man->asm_file, "JMPN :%zu\n", temp );
            break;
        case LESS_INTERP:
            fprintf( man->asm_file, "JMPP :%zu\n"
                                    "JMPZ :%zu\n", temp, temp );
            break;
            break;
        case EQUAL_INTERP:
            fprintf( man->asm_file, "JMPZ :%zu\n", temp );
            break;
        default:
            printlg( "Fatal failure. %s:%d\n", __FILE__, __LINE__ );
            man->stat = Error_leg;
            return Error_leg;
    }

    result *= assemble_node( man, curr->right );
    fprintf( man->asm_file, "JMP :%zu\n"
                            ":%zu\n", back, temp );
    fprintf( man->asm_file, "#==============\n\n" );
    return result;
}


static bool
asm_If ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    bool result = true;
    const size_t end_label = count++;

    fprintf( man->asm_file, "#If_on_line_%zu\n", curr->line );

    result *= asm_Formula( man, curr->left->left );
    result *= asm_Formula( man, curr->left->right );
    fprintf( man->asm_file, "SUB\n"
                            "POP\n" );
    switch ( curr->left->data.opera )
    {
        case MORE_INTERP:
            fprintf( man->asm_file, "JMPN :%zu\n"
                                    "JMPZ :%zu\n", end_label, end_label );
            break;

        case LESS_INTERP:
            fprintf( man->asm_file, "JMPP :%zu\n"
                                    "JMPZ :%zu\n", end_label, end_label );
            break;

        case EQUAL_INTERP:
            fprintf( man->asm_file, "JMPP :%zu\n"
                                    "JMPN :%zu\n", end_label, end_label );
            break;
                default:
                    printlg( "Fatal failure. %s:%d\n", __FILE__, __LINE__ );
                    man->stat = Error_leg;
                    return Error_leg;
    }

    result *= assemble_node( man, curr->right );

    fprintf( man->asm_file, ":%zu\n", end_label );
    fprintf( man->asm_file, "#==============\n\n" );
    return result;
}


static bool
asm_Return ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    bool result = true;

    fprintf( man->asm_file, "#Returning_func\n" );

    result = asm_Formula( man, curr->left );

    fprintf( man->asm_file, "POP RAX\n%s\n\n", in_legend ? "HLT" : "RET" );

    return result;
}


static bool
asm_Assign ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    bool result = true;

    fprintf( man->asm_file, "#Assignment_of_<%s>\n", man->variables[ curr->left->data.varia ].label );

    if ( local_list_variable[ curr->left->data.varia ] == 0 )
    {
        local_list_variable[ curr->left->data.varia ] = ++variable_count;
        fprintf( man->asm_file, "PUSH 1\n"
                                "PUSH RBX\n"
                                "ADD\n"
                                "POP RBX\n" );
    }
    result = asm_Formula( man, curr->right );

    fprintf( man->asm_file, "POP [ RBP + %d ]\n\n", local_list_variable[ curr->left->data.varia ] - 1 );

    return result;
}


static bool
assemble_node ( legend_man_t* man, node_t* curr )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );
    assert( curr );

    switch ( curr->type )
    {
        case FUNC_CODE:
            return asm_Function( man, curr );

        case OPERA_CODE:
            switch ( curr->data.opera )
            {
                case ROOT_INTERP:
                case MAIN_INTERP:
                    variable_count = 0;
                    for ( int i = 0; i < 100; i++ )
                        local_list_variable[ i ] = 0;
                    if ( curr->data.opera == ROOT_INTERP )
                        fputs( "JMP :LegendEntry\n PUSH 0\n POP RBX\n", man->asm_file );
                    else
                    {
                        fputs( ":LegendEntry\n", man->asm_file );
                        in_legend = true;
                    }
                    if ( curr->left )
                        assemble_node( man, curr->left );
                    if ( curr->right )
                        assemble_node( man , curr->right );
                    if ( curr->data.opera == MAIN_INTERP )
                        in_legend = false;
                    break;
                case ASSIGN_INTERP: asm_Assign( man, curr ); break;
                case COMMA_INTERP:
                    if ( curr->left )
                        assemble_node( man, curr->left );
                    if ( curr->right )
                        assemble_node( man, curr->right );
                    break;

                case IF_INTERP:     asm_If     ( man, curr ); break;
                case WHILE_INTERP:  asm_While  ( man, curr ); break;
                case FOR_INTERP:    asm_For    ( man, curr ); break;
                case RETURN_INTERP: asm_Return ( man, curr ); break;
                case INPUT_INTERP:  asm_Input  ( man, curr ); break;
                case PRINT_INTERP:  asm_Print  ( man, curr ); break;

                default:
                    printlg( "Assembling failure.%s:%d\n\n", __FILE__, __LINE__ );
                    return false;
            }
            break;
        default:
            return false;
    }
    return true;
}


bool
assemble_legend ( legend_man_t* man )
{
    if ( !man || man->stat != Success_Legend )
        return false;

    assert( man );

    man->asm_file = fopend( "code/test.txt", "w" );

    fprintf( man->asm_file, "PUSH 1\n"
                            "POP RBP\n" );

    bool res =  assemble_node( man, man->code.top );
    fprintf( man->asm_file, "HLT\n" );

    fclosed( man->asm_file, "code/test.txt" );

    return res;
}
