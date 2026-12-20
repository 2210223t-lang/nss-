#include <assert.h>
#include <cstddef>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <cctype>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "legend_config.h"
#include "log.h"
#include "util.h"
#include "mmu_essentials.h"
#include "dsl.h"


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
    { "Begins",     OPEN_BODY_INTERP },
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

    // Lifespan and succession
    { "lineage",     LINEAGE_INTERP    },
    { "immortal",    IMMORTAL_INTERP   },
    { "age",         AGE_INTERP        },
    { "lifespan",    LIFESPAN_INTERP   },
    { "generation",  GENERATION_INTERP },

    // Global properties
    { "renown",      RENOWN_INTERP },
    { "year",        YEAR_INTERP   },

    // Some shit
    { "swears",      SWEARS_INTERP  },
    { "oath",        OATH_INTERP    },
    { "eternal",     ETERNAL_INTERP },

    // Stuff
    { "the",         THE_INTERP },
    { "of",          OF_INTERP  },
    { "his",         HIS_INTERP },
    { "her",         HER_INTERP },
    { "a",           A_INTERP   },
    { "an",          AN_INTERP  },
    { "to",          TO_INTERP  },

    { "gayneth",    PLUS_INTERP  },
    { "forfeyteth",  MINUS_INTERP },
    { "multiplyed",  MUL_INTERP   },
    { "deuyded",     DIV_INTERP   },
    { "/",           DIV_INTERP   },

    // Comparison operators
    { "-|==>",       MORE_INTERP      },
    { "<==|-",       LESS_INTERP      },
    { "equall",      EQUAL_INTERP     },
    { "unequall",    NOT_EQUAL_INTERP },

    // Logical operators
    { "and",         AND_INTERP },
    { "or",          OR_INTERP  },
    { "nat",         NOT_INTERP },

    // Delimiters
    { "wythin",      OPEN_BRACKET_INTERP },
    { "beyonde",     CLOS_BRACKET_INTERP },
    { ",",           COMMA_INTERP        },
    { ".",           END_STATEMENT_INTERP },

    // Variable declaration
    { "Beholde",     VARIABLE_INTERP },
    { "wyth",        WITH_INTERP     },
    { "honour",      HONOUR_INTERP   },
    { "wayfarer",    CONST_INTERP    },

    // Program structure
    { "legende",     MAIN_INTERP     },
    { "epiloge",     END_MAIN_INTERP },
    { "chapytre",    FUNCTION_INTERP },
    { "Begynneth",   OPEN_BODY_INTERP },
    { "Thus",        THUS_INTERP     },
    { "endeth",      ENDS_INTERP     },
    { "Offre",       OFFER_INTERP    },
    { "trybute",     RETURN_INTERP   },

    // Control flow
    { "Thurghout",   FOR_INTERP    },
    { "Whyle",       WHILE_INTERP  },
    { "Yf",          IF_INTERP     },
    { "Ellis",       ELSE_INTERP   },
    { "passed",      PASSED_INTERP },
    { "yeres",       YEARS_INTERP  },
    { "assaye",      TRIAL_INTERP  },

    // Input / Output
    { "Lette",       LET_INTERP   },
    { "mynstrel",    BARD_INTERP  },
    { "mynstrels",   BARDS_INTERP },
    { "synge",       PRINT_INTERP },
    { "herken",      INPUT_INTERP },

    // Knight actions
    { "offreth",     OFFERS_INTERP   },
    { "prayere",     INC_INTERP      },
    { "committeth",  COMMITS_INTERP  },
    { "synne",       DEC_INTERP      },
    { "receyveth",   RECEIVES_INTERP },
    { "blessyng",    ASSIGN_INTERP   },
    { "enheriteth",  INHERIT_INTERP  },
    { "falleth",     FALLS_INTERP    },

    // Duels
    { "chalengeth", CHALLENGES_INTERP },
    { "duell",       DUEL_INTERP       },

    // Logging
    { "reyseth",     RAISES_INTERP },
    { "lowereth",    LOWERS_INTERP },
    { "baner",       BANNER_INTERP },

    // Lifespan and succession
    { "lynage",      LINEAGE_INTERP    },
    { "immortall",   IMMORTAL_INTERP   },
    { "age",         AGE_INTERP        },
    { "lyf",         LIFESPAN_INTERP   },
    { "generacion",  GENERATION_INTERP },

    // Global properties
    { "renoun",      RENOWN_INTERP },
    { "yere",        YEAR_INTERP   },

    // Some shit
    { "swereth",     SWEARS_INTERP  },
    { "othe",        OATH_INTERP    },
    { "eternall",    ETERNAL_INTERP },

    // Stuff
    { "the",         THE_INTERP },
    { "of",          OF_INTERP  },
    { "hys",         HIS_INTERP },
    { "hir",         HER_INTERP },
    { "a",           A_INTERP   },
    { "an",          AN_INTERP  },
    { "to",          TO_INTERP  },

    { nullptr, ROOT_INTERP }
};



static bool
is_opera ( char cursor );


static size_t
add_varia ( legend_man_t* man, char* name )
{
    if ( !man || man->stat != Success_Legend )
        return SIZE_MAX;

    assert( man );
    assert( name );

    if ( man->var_count >= man->var_size )
    {
        man->var_size *= 2;
        man->variables = ( variable_man_t* ) realloc( man->variables, sizeof( variable_man_t ) * man->var_size );
        assert( man->variables );
    }

    man->variables[ man->var_count ].last_init = 0;
    man->variables[ man->var_count ].label = name;
    return man->var_count++;
}


static size_t
handle_varia ( legend_man_t* man, char* name )
{
    if ( !man || man->stat != Success_Legend )
        return SIZE_MAX;

    assert( man );
    assert( name );

    if ( man->var_count >= man->var_size )
    {
        man->var_size *= 2;
        man->variables = ( variable_man_t* ) realloc( man->variables, sizeof( variable_man_t ) * man->var_size );
        assert( man->variables );
    }

    for ( size_t i = 0; i < man->var_count; i++ )
        if ( !strcmp( name, man->variables[ i ].label ) )
        {
            free( name );
            return i;
        }
    return add_varia ( man, name );
}


static void
skip_line ( char** cursor )
{
    assert( cursor );

    while ( **cursor != '\n' && **cursor )
        ( *cursor )++;

    if ( **cursor )
        ( *cursor )++;
}


static size_t
Getsize( int fd )
{
    struct stat buf = {};
    fstat( fd, &buf );

    return (size_t)buf.st_size;
}


static char*
read_opera ( char** cursor )
{
    assert( cursor );

    size_t count = 0;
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
        printlg( "<%d>", *cursor );
        printlg( "%c", *( cursor++ ) );
    }
    if ( !was_printed )
        while( ( 'a' <= *cursor && *cursor <= 'z' ) ||
               ( 'A' <= *cursor && *cursor <= 'Z' ) || *cursor == '_' )
        {
            printlg( "<%d>", *cursor );
            printlg( "%c", *( cursor++ ) );
        }
    printlg( ">\n\n" );
}


static char*
read_word ( char** cursor )
{
    assert( cursor );

    size_t count = 0;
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
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    node_t* res = nullptr;
    char* name = nullptr;
    int i = 0;

    name = read_word( cursor );

    if ( !strcmp( name, "wanderer" ) )
    {
        free( name );
        return Success_Legend;
    }

    while ( list[ i ].label && !res )
    {
        // TODO: macros like NUM_(n), VAR_(name), ...
        if ( !strcmp( list[ i ].label, name ) )
        {
            res =__OPE( list[ i ].code );
            free( name );
        }
        i++;
    }
    if ( !res )
        res = Newnode( man, VARIA_CODE, (node_data_t){ .varia = handle_varia( man, name ) }, nullptr, nullptr );
    checki( res, "Error: nullptr node allocation" );

    res->line = line;

    if ( *curr )
        ( *curr )->right = res;

    *curr = res;
    return Success_Legend;
}


static Errors_legend
handle_num( legend_man_t* man, char** cursor, node_t** curr, const size_t line )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    char* cursor_back = nullptr;
    node_t* res = nullptr;
    double val = strtod( *cursor, &cursor_back );
    if ( cursor_back > *cursor && cursor_back[-1] == '.' )
        cursor_back--;

    *cursor = cursor_back;

    res = Newnode( man, KONST_CODE, node_data_t{ .konst = val }, nullptr, nullptr );
    res->line = line;

    if ( *curr )
        ( *curr )->right = res;

    *curr = res;
    return Success_Legend;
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

//FIXME struct parse_context { ... } CTX <--- context
static Errors_legend
handle_opera ( legend_man_t* man, char** cursor, node_t** curr, const size_t line )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    assert( man );
    assert( cursor );
    assert( *cursor );
    assert( curr );

    char* val = nullptr;
    node_t* res = nullptr;
    int i = 0;

    val = read_opera( cursor );

    while ( list[ i ].label && !res )
    {
        if ( !strcmp( list[ i ].label, val ) )
            res = Newnode( man, OPERA_CODE, node_data_t{ .opera = list[ i ].code }, nullptr, nullptr );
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
    return Success_Legend;
}


static Errors_legend
tokenize ( legend_man_t* man, char* text )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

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
                return Success_Legend;

            case '\0':
                printlg( "Failed tokenization: missing final symbol.\n\n" );
                return Error_leg;

            case '|'://Comments
                skip_line( &cursor );
                line++;
                break;

            case ' ': cursor++; break;
            case '\t':cursor++; break;
            case '\n': cursor++; line++; break;

            //FIXME: perenesty proverky v funkcii
            default:
                if ( isalpha( *cursor ) || *cursor == '_' )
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

//================CAT functions===================
/// Checks a sequence of tokens which can be a one operator
#define MERGE_TOKENS(curr, result, ...)                     \
    merge_tokens(                                           \
        ( curr ),                                           \
        ( opera_codes_e[] ){ __VA_ARGS__ },                 \
        sizeof( ( opera_codes_e[] ){ __VA_ARGS__ } ) /      \
        sizeof( opera_codes_e ),                            \
        ( result ) )


static bool
merge_tokens ( node_t* curr,
               const opera_codes_e* codes,
               size_t count,
               opera_codes_e result )
{
    assert( curr );
    assert( codes );

    node_t* next = curr->right;

    for ( size_t i = 0; i < count; i++ )
    {
        if ( !next ||
             next->type != OPERA_CODE ||
             next->data.opera != codes[i] )
        {
            return false;
        }

        next = next->right;
    }
    while ( curr->right != next )
    {
        node_t* tmp = curr->right;

        curr->right = tmp->right;
    }
    curr->data.opera = result;
    return true;
}


static Errors_legend
cat_tokens ( legend_man_t* man )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    assert( man );

    node_t* curr = man->code.top->right;

    while ( curr )
    {
        if ( curr->type == OPERA_CODE )
        {
            switch ( curr->data.opera )
            {
                case OFFERS_INTERP:
                    MERGE_TOKENS(curr, INC_INTERP,
                                A_INTERP, INC_INTERP);
                    break;

                case COMMITS_INTERP:
                    MERGE_TOKENS(curr, DEC_INTERP,
                                A_INTERP, DEC_INTERP);
                    break;

                case RECEIVES_INTERP:
                    MERGE_TOKENS(curr, ASSIGN_INTERP,
                                THE_INTERP, ASSIGN_INTERP, OF_INTERP);
                    break;

                case INHERIT_INTERP:
                    MERGE_TOKENS(curr, INHERIT_INTERP,
                                THE_INTERP, HONOUR_INTERP, OF_INTERP);
                    break;

                case LET_INTERP:
                    MERGE_TOKENS(curr, PRINT_INTERP,
                                THE_INTERP, BARD_INTERP, PRINT_INTERP);
                    break;

                case RAISES_INTERP:
                    MERGE_TOKENS(curr, RAISES_INTERP,
                                HIS_INTERP, BANNER_INTERP);
                    break;

                case LOWERS_INTERP:
                    MERGE_TOKENS(curr, LOWERS_INTERP,
                                HIS_INTERP, BANNER_INTERP);
                    break;

                case OFFER_INTERP:
                    MERGE_TOKENS(curr, RETURN_INTERP,
                                RETURN_INTERP);
                    break;

                case THUS_INTERP:
                    MERGE_TOKENS(curr, THUS_INTERP,
                                PASSED_INTERP, THE_INTERP, YEARS_INTERP);
                    break;

                default:
                    break;
            }
        }
        curr = curr->right;
    }

    return Success_Legend;
}
//=====================================================



Errors_legend
handle_token ( legend_man_t* man, const char* filename )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    assert( man );

    //==========Stream-related block===========
    int fd = open( filename, O_RDONLY );
    char* text = ( char* ) mmap( 0, Getsize( fd ), PROT_READ, MAP_PRIVATE, fd, 0 );
    checki( text != MAP_FAILED, "Error: failed to mmap code-base." );
    //=========================================
    //===========Trivial tokenization final==========
    checki( tokenize( man, text ) != Error_leg, 0 );

    munmap( text, Getsize( fd ) );
    close( fd );
    //===============================================

    //===========Extra loop for cat============
    checki( cat_tokens( man ) == Success_Legend, "Error: tokenization failure." );

    return Success_Legend;
}
