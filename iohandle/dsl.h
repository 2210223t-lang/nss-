#pragma once


#include "../legend_config.h"
#include "../mmu/mmu_essentials.h"

#define __KON( val ) NewNode( man, KONST_CODE, { .konst = val }, nullptr, nullptr )
#define __NEG( node ) NewNode( man, OPERA_CODE, { .opera = '*' }, __KON( -1 ), node )
#define __VARIA( varia ) NewNode( man, VARIA_CODE, { .varia = varia }, nullptr, nullptr )

#define __ADD( left, right ) NewNode( man, OPERA_CODE, { .opera = '+' }, left, right )
#define __MUL( left, right ) NewNode( man, OPERA_CODE, { .opera = '*' }, left, right )
#define __SUB( left, right ) NewNode( man, OPERA_CODE, { .opera = '-' }, left, right )
#define __DIV( left, right ) NewNode( man, OPERA_CODE, { .opera = '/' }, left, right )
#define __POW( left, right ) NewNode( man, OPERA_CODE, { .opera = '^' }, left, right )
#define __LN( right ) NewNode( man, OPERA_CODE, { .opera = 'l' }, __KON( E ),  right )
#define __SIN( left ) NewNode( man, OPERA_CODE, { .opera = 's' },  left, nullptr )
#define __COS( left ) NewNode( man, OPERA_CODE, { .opera = 'c' },  left, nullptr )
#define __TAN( left ) NewNode( man, OPERA_CODE, { .opera = 't' },  left, nullptr )
