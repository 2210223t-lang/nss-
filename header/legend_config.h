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
    CLOS_BRACKET = 1,
    OPEN_BRACKET = 2,
    MORE = 3,
    LESS = 4,
    PLUS = 5,
    MINUS = 6,
    DIV = 7,
    POW = 8,
    MUL = 9,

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


