#pragma once

#include <stdlib.h>


enum
DATA_TYPES
{
    KONST_CODE = 1,
    OPERA_CODE = 2,
    VARIA_CODE = 3,
    SENT_CODE  = 4,
};

enum
OPERA_CODES
{
    CLOS_BRACKET_INTERP = 1,
    OPEN_BRACKET_INTERP = 2,
    MORE_INTERP = 3,
    LESS_INTERP = 4,
    PLUS_INTERP = 5,
    MINUS_INTERP = 6,
    DIV_INTERP = 7,
    POW_INTERP = 8,
    MUL_INTERP = 9,
    ROOT_INTERP = 10,
    COMMA_INTERP = 11,
    VARIABLE_INTERP = 12,
    FUNCTION_INTERP = 13,
    EQUAL_INTERP = 14,
    MAIN_INTERP = 15,


};

enum
Errors_legend
{
    Success_leg = 0,
    Error_leg = -1,
};

//============Names======
typedef
struct
{
    char* name;
    size_t size;
    size_t age;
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
    uint64_t code;
};

typedef
union
{
    double   konst;
    uint64_t varia;
    size_t   opera;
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
} legend_man_t;


