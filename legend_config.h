#pragma once

#include <stdlib.h>


enum
DATA_TYPES
{
    KONST_CODE = 1,
    OPERA_CODE = 2,
    VARIA_CODE = 3,
};


enum
Errors_legend
{
    Success_leg = 0,
    Error_leg = -1,
};

//============Names======
struct
name_data
{
    char* name;
    size_t size;
    size_t age;
    //FIXME add type reading
};


struct
names_man
{
    name_data* names;
    size_t quantity;
    size_t capacity;
};
//=============MMU structures==========
struct
zone
{
    char* data_zone;
    size_t quantity;
};

struct
mmu_man
{
    zone* area;
    size_t quantity;
    size_t capacity;
};
//============Diff global structures============
union
node_data
{
    double   konst;
    uint64_t varia;
    size_t   opera;
};

struct
node
{
    node* left;
    node* right;
    node_data data;
    int type;
};


struct
tree
{
    node* top;
    size_t quantity;
};


struct
legend_man
{
    tree code;
    mmu_man mmu;
    names_man nam;
};


