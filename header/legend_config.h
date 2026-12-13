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
name_data_t
{
    char* name;
    size_t size;
    size_t age;
    //FIXME add type reading
};


struct
names_man_t
{
    name_data_t* names;
    size_t quantity;
    size_t capacity;
};
//=============MMU structures==========
struct
zone_t
{
    char* data_zone;
    size_t quantity;
};

struct
mmu_man
{
    zone_t* area;
    size_t quantity;
    size_t capacity;
};
//============Diff global structures============
union
node_data_t
{
    double   konst;
    uint64_t varia;
    size_t   opera;
};

struct
node_t
{
    node_t* left;
    node_t* right;
    node_data_t data;
    int type;
};


struct
tree_t
{
    node_t* top;
    size_t quantity;
};


struct
legend_man_t
{
    tree_t code;
    mmu_man mmu;
    names_man_t nam;
};


