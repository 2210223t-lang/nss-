#pragma once

#include <stdlib.h>
#include <stdio.h>

// TODO: rename to data_type or data_type_t
enum
data_types_e
{
    KONST_CODE = 1,
    OPERA_CODE = 2,
    VARIA_CODE = 3,
    SENT_CODE  = 4,
    FUNC_CODE  = 5,
    CALL_CODE  = 6,
};

enum
name_types_e
{
    KNIGHT_CODE = 1,
    DYNASTY_CODE = 2,
    FUNCTION_CODE = 3,
};

// TODO: struct for tokens
enum opera_codes_e
{
    ROOT_INTERP          = 0,
    UNKNOWN_INTERP       = -1,

    // Arithmetic operators
    PLUS_INTERP          = 1,
    MINUS_INTERP         = 2,
    MUL_INTERP           = 3,
    DIV_INTERP           = 4,

    // Comparison operators
    MORE_INTERP          = 5,
    LESS_INTERP          = 6,
    EQUAL_INTERP         = 7,
    NOT_EQUAL_INTERP     = 8,

    // Logical operators
    AND_INTERP           = 9,
    OR_INTERP            = 10,
    NOT_INTERP           = 11,

    // Delimiters
    OPEN_BRACKET_INTERP  = 12,
    CLOS_BRACKET_INTERP  = 13,
    COMMA_INTERP         = 14,
    END_STATEMENT_INTERP = 15,

    // Variable declaration
    VARIABLE_INTERP      = 16,
    WITH_INTERP          = 17,
    HONOUR_INTERP        = 18,
    CONST_INTERP         = 19,

    // Program structure
    MAIN_INTERP          = 20,
    END_MAIN_INTERP      = 21,
    FUNCTION_INTERP      = 22,
    THUS_INTERP          = 23,
    ENDS_INTERP          = 24,
    OFFER_INTERP         = 25,
    RETURN_INTERP        = 26,

    // Control flow
    FOR_INTERP           = 27,
    WHILE_INTERP         = 28,
    IF_INTERP            = 29,
    ELSE_INTERP          = 30,
    PASSED_INTERP        = 31,
    YEARS_INTERP         = 32,
    TRIAL_INTERP         = 33,

    // Input / Output
    LET_INTERP           = 34,
    BARD_INTERP          = 35,
    BARDS_INTERP         = 36,
    PRINT_INTERP         = 37,
    INPUT_INTERP         = 38,

    // Knight actions
    OFFERS_INTERP        = 39,
    INC_INTERP           = 40,
    COMMITS_INTERP       = 41,
    DEC_INTERP           = 42,
    RECEIVES_INTERP      = 43,
    ASSIGN_INTERP        = 44,
    INHERIT_INTERP       = 45,
    FALLS_INTERP         = 46,

    // Duels
    CHALLENGES_INTERP    = 47,
    DUEL_INTERP          = 48,

    // Logging
    RAISES_INTERP        = 49,
    LOWERS_INTERP        = 50,
    BANNER_INTERP        = 51,

    // Lifetime and succession
    LINEAGE_INTERP       = 52,
    IMMORTAL_INTERP      = 53,
    AGE_INTERP           = 54,
    LIFESPAN_INTERP      = 55,
    GENERATION_INTERP    = 56,

    // Global properties
    RENOWN_INTERP        = 57,
    YEAR_INTERP          = 58,

    // Oaths
    SWEARS_INTERP        = 59,
    OATH_INTERP          = 60,
    ETERNAL_INTERP       = 61,

    // Auxiliary words
    THE_INTERP           = 62,
    OF_INTERP            = 63,
    HIS_INTERP           = 64,
    HER_INTERP           = 65,
    A_INTERP             = 66,
    AN_INTERP            = 67,
    TO_INTERP            = 68,

    // Non-keyword tokens
    IDENTIFIER_INTERP    = 69,
    NUMBER_INTERP        = 70,
    EOF_INTERP           = 71,

    // Additional arithmetic operations
    POW_INTERP           = 72,
    LN_INTERP            = 73,
    SIN_INTERP           = 74,
    COS_INTERP           = 75,
    TAN_INTERP           = 76,

    OPEN_BODY_INTERP     = 77,
    TOKEN_COUNT_INTERP   = 78
};
// FIXME: codestyle

enum
Errors_legend
{
    Success_Legend = 0,
    Error_leg = -1,
};

//============Names======
typedef
struct
{
    char* name;
    size_t size;
    size_t age;
    name_types_e type;
    //FIXME add type reading
} name_data_t;

typedef
struct
{
    name_data_t* names;
    size_t quantity;
    size_t capacity;
} names_man_t;
//=============MMU structures==========
typedef
struct
{
    char* data_zone;
    size_t quantity;
} zone_t;

typedef
struct
{
    zone_t* area;
    size_t quantity;
    size_t capacity;
} mmu_man_t;
//============Diff global structures============
struct
terminal_word
{
    const char* label;
    opera_codes_e code;
};

struct
variable_man_t
{
    char* label;
    size_t last_init;
    size_t code;
};

typedef
union
{
    double   konst;
    uint64_t varia;
    opera_codes_e   opera;
    char*     sent;
} node_data_t;

struct
node_t
{
    struct node_t* left;
    struct node_t* right;
    node_data_t data;
    size_t line;
    int type;
};

typedef
struct
{
    node_t* top;
    size_t quantity;
} tree_t;

typedef
struct
{
    tree_t code;
    mmu_man_t mmu;
    names_man_t nam;
    variable_man_t* variables;
    size_t var_count;
    size_t var_size;
    size_t func_id;
    FILE* asm_file;
    bool verbose;
    Errors_legend stat;
} legend_man_t;


