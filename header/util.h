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
                                man->stat = Error_leg;\
                                return NULL; } } while ( 0 )


#define fopend( file, key ) fopen( file, key );\
                            do {\
                                printlg( "Opening file <%s> in %s:%d\n\n", file, __FILE__, __LINE__ );\
                                if ( man->verbose )\
                                    fprintf( stderr, "Opening file <%s> in %s:%d\n\n", file, __FILE__, __LINE__ );\
                            } while( 0 )\

#define fclosed( stream, file ) do { \
                            fclose( stream );\
                            printlg( "Closing file <%s> in %s:%d\n\n", file, __FILE__, __LINE__ );\
                            if ( man->verbose )\
                                fprintf( stderr, "Closing file <%s> in %s:%d\n\n", file, __FILE__, __LINE__ );\
                        } while( 0 )\


#define printdb( sent ) do {\
                        printlg( sent );\
                        if ( man->verbose )\
                            fprintf( stderr, sent );\
                        } while( 0 )
