#include <assert.h>
#include <stdio.h>

#include "../legend_config.h"
#include "../debug/util.h"

static bool was_init = false;

static const size_t ZONE_SIZE = 30;
static const size_t MIN_ZONE_CAPACITY = 5;



static int
extend_mmu ( mmu_man* mmu )
{
    assert( mmu );

    mmu->capacity *= 2;

    mmu->area = ( zone* ) realloc( mmu->area, mmu->capacity * sizeof ( zone* ) );

    checki( mmu->area, "Error: failed to extend mmu." );
    return Success_leg;
}

static int
init_new_zone ( mmu_man* mmu )
{
    assert( mmu );

    mmu->quantity++;

    if ( mmu->quantity > mmu->capacity )
        if ( extend_mmu ( mmu ) != Success_leg )
            return Error_leg;



}


int
init_mmu ( legend_man* man )
{
    assert( man );

    man->mmu.area = 0;

    man->mmu.quantity = 1;

    was_init = true;
    return Success_leg;
}


