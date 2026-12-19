#pragma once

#include "legend_config.h"


Errors_legend
init_mmu ( legend_man_t* man );

node_t*
find_space_node_t ( legend_man_t* man );

Errors_legend
destr_mmu ( legend_man_t* man );
