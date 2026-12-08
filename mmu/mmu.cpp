#include <assert.h>
#include <stdio.h>

#include "../legend_config.h"

static bool was_init = false;

static const size_t ZONE_SIZE = 30;


int
init_mmu ( legend_man* man )
{
    assert( man );



    man->mmu.quantity = 1;
    was_init = true;
    return Success_leg;
}


