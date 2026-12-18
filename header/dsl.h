#pragma once

#include "legend_config.h"
#include "mmu_essentials.h"

const double E = 2.718281828459045;

#define __KON( val ) Newnode( man, KONST_CODE, { .konst = ( val ) }, nullptr, nullptr )
#define __OPE( val ) Newnode( man, OPERA_CODE, { .opera = ( val ) }, nullptr, nullptr )
#define __SEN( val ) Newnode( man, VARIA_CODE, { .sent  = ( val ) }, nullptr, nullptr )
// #define __VAR( val ) Newnode( man, VARIA_CODE, { .var})

#define __NEG( operand ) __MUL( __KON( -1 ), ( operand ) )
#define __VARIA( index ) Newnode( man, VARIA_CODE, { .varia = ( index ) }, nullptr, nullptr )

#define __ADD( left, right ) Newnode( man, OPERA_CODE, { .opera = PLUS_INTERP  }, ( left ), ( right ) )
#define __MUL( left, right ) Newnode( man, OPERA_CODE, { .opera = MUL_INTERP   }, ( left ), ( right ) )
#define __SUB( left, right ) Newnode( man, OPERA_CODE, { .opera = MINUS_INTERP }, ( left ), ( right ) )
#define __DIV( left, right ) Newnode( man, OPERA_CODE, { .opera = DIV_INTERP   }, ( left ), ( right ) )
#define __POW( left, right ) Newnode( man, OPERA_CODE, { .opera = POW_INTERP   }, ( left ), ( right ) )
#define __LN( right ) Newnode( man, OPERA_CODE, { .opera = LN_INTERP  }, __KON( E ), ( right ) )
#define __SIN( left ) Newnode( man, OPERA_CODE, { .opera = SIN_INTERP }, ( left ), nullptr )
#define __COS( left ) Newnode( man, OPERA_CODE, { .opera = COS_INTERP }, ( left ), nullptr )
#define __TAN( left ) Newnode( man, OPERA_CODE, { .opera = TAN_INTERP }, ( left ), nullptr )
