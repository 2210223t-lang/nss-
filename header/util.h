#pragma once

#include "log.h"
#include "legend_config.h"


#define checki( condition, sentence ) do { if ( !( condition ) ) {\
                                if ( sentence != 0 )\
                                    printlg( "%s %s:%d\n\n", sentence, __FILE__, __LINE__ );\
                                return Error_leg; } } while ( 0 )

#define checkp( condition, sentence ) do { if ( !( condition ) ) {\
                                if ( sentence != 0 )\
                                    printlg( "%s %s:%d\n\n", sentence, __FILE__, __LINE__ );\
                                return nullptr; } } while ( 0 )
