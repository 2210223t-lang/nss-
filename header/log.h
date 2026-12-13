#pragma once

#include <limits.h>

const char logger_name[ PATH_MAX ] = "log.html";

int
logger_open ( void );

void
printlg ( const char* text, ... );

void
logger_close ( void );
