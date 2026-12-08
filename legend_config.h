#pragma once

#include <stdlib.h>


enum
Errors_legend
{
    Success_leg = 0,
    Error_leg = -1,
};
//=============MMU structures==========
struct
zone
{
    void* data_zone;
    size_t free_byte;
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


};


