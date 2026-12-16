#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <cctype>

#include "legend_config.h"
#include "log.h"
#include "util.h"
#include "mmu_essentials.h"

// RENAME keywords
static const terminal_word list[] =
{
    // TODO: ident
        // Arithmetic operators
    { "gains",       PLUS_INTERP  },
    { "forfeits",    MINUS_INTERP },
    { "magnified",   MUL_INTERP   },
    { "divided",     DIV_INTERP   },
    { "/",           DIV_INTERP   },

    // Comparison operators
    { "-|==>",       MORE_INTERP      },
    { "<==|-",       LESS_INTERP      },
    { "equals",      EQUAL_INTERP     },
    { "unequal",     NOT_EQUAL_INTERP },

    // Logical operators
    { "and",         AND_INTERP },
    { "or",          OR_INTERP  },
    { "not",         NOT_INTERP },

    // Delimiters
    { "within",      OPEN_BRACKET_INTERP  },
    { "beyond",      CLOS_BRACKET_INTERP  },
    { ",",           COMMA_INTERP         },
    { ".",           END_STATEMENT_INTERP },

    // Variable declaration
    { "Behold",      VARIABLE_INTERP },
    { "with",        WITH_INTERP     },
    { "honour",      HONOUR_INTERP   },
    { "wanderer",    CONST_INTERP    },

    // Program structure
    { "legend",      MAIN_INTERP     },
    { "epilogue",    END_MAIN_INTERP },
    { "chapter",     FUNCTION_INTERP },
    { "Thus",        THUS_INTERP     },
    { "ends",        ENDS_INTERP     },
    { "Offer",       OFFER_INTERP    },
    { "tribute",     RETURN_INTERP   },

    // Control flow
    { "Throughout",  FOR_INTERP    },
    { "Whilst",      WHILE_INTERP  },
    { "Should",      IF_INTERP     },
    { "Otherwise",   ELSE_INTERP   },
    { "passed",      PASSED_INTERP },
    { "years",       YEARS_INTERP  },
    { "trial",       TRIAL_INTERP  },

    // Input / Output
    { "Let",         LET_INTERP   },
    { "bard",        BARD_INTERP  },
    { "bards",       BARDS_INTERP },
    { "sing",        PRINT_INTERP },
    { "heed",        INPUT_INTERP },

    // Knight actions
    { "offers",      OFFERS_INTERP   },
    { "prayer",      INC_INTERP      },
    { "commits",     COMMITS_INTERP  },
    { "sin",         DEC_INTERP      },
    { "receives",    RECEIVES_INTERP },
    { "blessing",    ASSIGN_INTERP   },
    { "inherits",    INHERIT_INTERP  },
    { "falls",       FALLS_INTERP    },

    // Duels
    { "challenges",  CHALLENGES_INTERP },
    { "duel",        DUEL_INTERP       },

    // Logging
    { "raises",      RAISES_INTERP },
    { "lowers",      LOWERS_INTERP },
    { "banner",      BANNER_INTERP },

    // Lifetime and succession
    { "lineage",     LINEAGE_INTERP    },
    { "immortal",    IMMORTAL_INTERP   },
    { "age",         AGE_INTERP        },
    { "lifespan",    LIFESPAN_INTERP   },
    { "generation",  GENERATION_INTERP },

    // Global properties
    { "renown",      RENOWN_INTERP },
    { "year",        YEAR_INTERP   },

    // Oaths
    { "swears",      SWEARS_INTERP  },
    { "oath",        OATH_INTERP    },
    { "eternal",     ETERNAL_INTERP },

    // Auxiliary words
    { "the",         THE_INTERP },
    { "of",          OF_INTERP  },
    { "his",         HIS_INTERP },
    { "her",         HER_INTERP },
    { "a",           A_INTERP   },
    { "an",          AN_INTERP  },
    { "to",          TO_INTERP  },

    { nullptr, ROOT_INTERP }
};

static bool
is_opera ( char cursor );


static char*
read_opera ( char** cursor )
{
    assert( cursor );

    int count = 0;
    char* res = nullptr;

    if ( **cursor == '(' || **cursor == ')' || **cursor == ',' || **cursor == '.' )
    {
        ( *cursor )++;
        return strndup( ( ( *cursor ) - 1 ), 1 );
    }

     while ( **cursor == '=' || **cursor == '>' || **cursor == '<' ||
             **cursor == '-' || **cursor == '|' || **cursor == '/' || **cursor == '*' || **cursor == '+' )
    {
        count++;
        ( *cursor )++;
    }
    res = ( char* ) calloc( count + 1, sizeof ( char ) );
    checkp( res, "Error: can't allocate enough space" );

    memcpy( res, ( *cursor ) - count, count );
    res[ count ] = '\0';
    return res;

}

static void
handle_error ( char* cursor, const size_t line )
{
    assert( cursor );

    bool was_printed = false;

    printlg( "Error in %zu line. Incorrect word: <", line );
    while ( is_opera( *cursor ) )
    {
        was_printed = true;
        printlg( "%c", *( cursor++ ) );
    }
    if ( !was_printed )
        while( ( 'a' <= *cursor && *cursor <= 'z' ) ||
               ( 'A' <= *cursor && *cursor <= 'Z' ) || *cursor == '_' )
            printlg( "%c", *( cursor++ ) );
    printlg( ">\n\n" );
}


static char*
read_word ( char** cursor )
{
    assert( cursor );

    int count = 0;
    char* res = nullptr;

    while( ( 'a' <= **cursor && **cursor <= 'z' ) ||
           ( 'A' <= **cursor && **cursor <= 'Z' ) || **cursor == '_' )
    {
        ( *cursor )++;
        count++;
    }

    res = ( char* ) calloc( count + 1, sizeof ( char ) );
    checkp( res, "Error: can't allocate enough space" );

    memcpy( res, ( *cursor ) - count, count );
    res[ count ] = '\0';
    return res;
}


static Errors_legend
handle_word ( legend_man_t* man, char** cursor, node_t** curr, size_t line )
{
    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    node_t* res = nullptr;
    char* name = nullptr;
    uint32_t n = 0;
    int i = 0;

    name = read_word( cursor );

    while ( list[ i ].label && !res )
    {
        // TODO: macros like NUM_(n), VAR_(name), ...
        if ( !strcmp( list[ i ].label, name ) )
            res = Newnode( man, OPERA_CODE, (node_data_t){ .opera = list[ i ].code }, *curr, nullptr );
        i++;
    }
    if ( !res )
        res = Newnode( man, VARIA_CODE, (node_data_t){ .sent = name }, *curr, nullptr );
    checki( res, "Error: nullptr node allocation" );

    res->line = line;

    if ( *curr )
        ( *curr )->right = res;

    free( name );
    *curr = res;

    return Success_leg;
}


static Errors_legend
handle_num( legend_man_t* man, char** cursor, node_t** curr, const size_t line )
{
    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    char* cursor_back = nullptr;
    node_t* res = nullptr;
    double val = strtod( *cursor, &cursor_back );

    *cursor = cursor_back;

    res = Newnode( man, KONST_CODE, node_data_t{ .konst = val }, *curr, nullptr );

    res->line = line;

    if ( *curr )
        ( *curr )->right = res;

    *curr = res;
    return Success_leg;
}


static bool
is_opera ( char cursor )
{

    if ( cursor == '-' || cursor == '+' || cursor == '|' ||
         cursor == '/' || cursor == '*' || cursor == '=' ||
         cursor == '>' || cursor == '<' || cursor == ')' ||
         cursor == '(' || cursor == ',' || cursor == '.' )
        return true;

    return false;
}


static Errors_legend
handle_opera ( legend_man_t* man, char** cursor, node_t** curr, const size_t line )
{
    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    char* val = nullptr;
    node_t* res = nullptr;
    int code = 0;
    uint32_t offset = 0;
    int i = 0;

    val = read_opera( cursor );

    while ( list[ i ].label && !res )
    {
        if ( !strcmp( list[ i ].label, val ) )
            res = Newnode( man, OPERA_CODE, node_data_t{ .opera = list[ i ].code }, *curr, nullptr );
        i++;
    }
    if ( !res )
    {
        handle_error( *cursor, line );
        return Error_leg;
    }
    res->line = line;

    if ( *curr )
        ( *curr )->right = res;

    free( val );
    *curr = res;
    return Success_leg;
}


Errors_legend
tokenize ( legend_man_t* man, char* text )
{
    assert( man );
    assert( text );

    char* cursor = text;
    int line = 0;
    node_t* root = Newnode( man, OPERA_CODE, { .opera = ROOT_INTERP }, nullptr, nullptr );
    man->code.top = root;


    while ( true )
    {
        switch ( *cursor )
        {
            case '$'://TODO maybe change final char
                printlg( "End of tokenization.\n\n" );
                return Success_leg;

            case '\0':
                printlg( "Failed tokenization: missing final symbol.\n\n" );
                return Error_leg;

            case ' ': cursor++; break;
            case '\t':cursor++; break;
            case '\n': cursor++; line++; break;

            //FIXME: perenesty proverky v funkcii
            default:
                if ( isalpha( *cursor ) )
                    checki( handle_word(  man, &cursor, &root, line ) != Error_leg, "Error: end of tokenization." );
                else if ( isdigit( *cursor ) )
                    checki( handle_num(   man, &cursor, &root, line ) != Error_leg, "Error: end of tokenization." );
                else if ( is_opera( *cursor ) )
                    checki( handle_opera( man, &cursor, &root, line ) != Error_leg, "Error: end of tokenization." );
                else
                {
                    fprintf( stderr, "Error in %zd position", cursor - text );
                    return Error_leg;
                }
        }
    }
}
