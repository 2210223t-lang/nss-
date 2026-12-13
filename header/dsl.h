#pragma once


#include "legend_config.h"
#include "mmu_essentials.h"

#define __KON( val ) Newnode_t( man, KONST_CODE, { .konst = val }, nullptr, nullptr )
#define __NEG( node_t ) Newnode_t( man, OPERA_CODE, { .opera = '*' }, __KON( -1 ), node_t )
#define __VARIA( varia ) Newnode_t( man, VARIA_CODE, { .varia = varia }, nullptr, nullptr )

#define __ADD( left, right ) Newnode_t( man, OPERA_CODE, { .opera = '+' }, left, right )
#define __MUL( left, right ) Newnode_t( man, OPERA_CODE, { .opera = '*' }, left, right )
#define __SUB( left, right ) Newnode_t( man, OPERA_CODE, { .opera = '-' }, left, right )
#define __DIV( left, right ) Newnode_t( man, OPERA_CODE, { .opera = '/' }, left, right )
#define __POW( left, right ) Newnode_t( man, OPERA_CODE, { .opera = '^' }, left, right )
#define __LN( right ) Newnode_t( man, OPERA_CODE, { .opera = 'l' }, __KON( E ),  right )
#define __SIN( left ) Newnode_t( man, OPERA_CODE, { .opera = 's' },  left, nullptr )
#define __COS( left ) Newnode_t( man, OPERA_CODE, { .opera = 'c' },  left, nullptr )
#define __TAN( left ) Newnode_t( man, OPERA_CODE, { .opera = 't' },  left, nullptr )
