#include <assert.h>
#include <stdio.h>

#include "../legend_config.h"
#include "../debug/util.h"

static bool was_init = false;

static const size_t ZONE_SIZE = 30;
static const size_t MIN_ZONE_QUANTITY = 5;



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

    if ( ++mmu->quantity > mmu->capacity )
        if ( extend_mmu ( mmu ) != Success_leg )
            return Error_leg;

    mmu->area[ mmu->quantity - 1 ].quantity = 0;
    mmu->area[ mmu->quantity - 1 ].data_zone = ( char* ) calloc( ZONE_SIZE, sizeof( node ) );

    checki( mmu->area[ mmu->quantity - 1 ].data_zone, "Error: can't allocate space for new zone." );
    return Success_leg;
}


int
init_mmu ( legend_man* man )
{
    assert( man );

    man->mmu.capacity = MIN_ZONE_QUANTITY;

    man->mmu.area = ( zone* ) calloc( MIN_ZONE_QUANTITY, sizeof( zone* ) );
    checki( man->mmu.area, "Error: can't allocate space for mmu." );

    if ( init_new_zone( &man->mmu ) != Success_leg )
        return Error_leg;

    was_init = true;
    return Success_leg;
}


char*
find_space_node ( legend_man* man )
{
    assert( man );

    mmu_man* mmu = &man->mmu;

    if ( mmu->area[ mmu->quantity - 1 ].quantity >= ZONE_SIZE )
        if ( init_new_zone( mmu ) == Error_leg )
            return nullptr;

    return mmu->area[ mmu->quantity - 1 ].data_zone + sizeof( node ) * ( mmu->area[ mmu->quantity - 1 ].quantity++ );
}


int
destr_mmu ( legend_man* man )
{
    assert( man );

    for ( int i = 0; i < man->mmu.quantity; i++ )
        free( man->mmu.area[ i ].data_zone );

    free( man->mmu.area );

    man->mmu = {};
    return Success_leg;
}


