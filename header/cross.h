#pragma once

#include "legend_config.h"


Errors_legend
write ( legend_man_t* man );

Errors_legend
read ( legend_man_t* man, const char* filename );

Errors_legend
print_legend ( const legend_man_t* man, FILE* out );
