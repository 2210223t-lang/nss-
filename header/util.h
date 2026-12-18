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


#define checka( condition, sentence ) do { if ( !( condition ) ) {\
                                if ( sentence != 0 && res )\
                                    printlg( "Error: %zu line.%s", res->line, sentence );\
                                else \
                                    fprintf( stderr, "Error appeared in %s:%d\n", __FILE__, __LINE__ );\
                                exit ( 1 ); } } while ( 0 )
