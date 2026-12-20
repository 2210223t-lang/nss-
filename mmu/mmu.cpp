#include <assert.h>
#include <cstddef>
#include <stdio.h>

#include "legend_config.h"
#include "util.h"

static bool was_init = false;

static const size_t ZONE_SIZE = 30;
static const size_t MIN_ZONE_QUANTITY = 5;



static Errors_legend
extend_mmu ( mmu_man_t* mmu )
{
    assert( mmu );

    mmu->capacity *= 2;

    mmu->area = ( zone_t* ) realloc( mmu->area, mmu->capacity * sizeof ( zone_t ) );

    checki( mmu->area, "Error: failed to extend mmu." );
    return Success_Legend;
}

static Errors_legend
init_new_zone ( mmu_man_t* mmu )
{
    assert( mmu );

    if ( ++mmu->quantity > mmu->capacity )
        if ( extend_mmu ( mmu ) != Success_Legend )
            return Error_leg;

    mmu->area[ mmu->quantity - 1 ].quantity = 0;
    mmu->area[ mmu->quantity - 1 ].data_zone = ( char* ) calloc( ZONE_SIZE, sizeof( node_t ) );

    checki( mmu->area[ mmu->quantity - 1 ].data_zone, "Error: can't allocate space for new zone." );
    return Success_Legend;
}


Errors_legend
init_mmu ( legend_man_t* man )
{
    if ( !man || man->stat != Success_Legend )
        return Error_leg;

    assert( man );
    man->mmu.capacity = MIN_ZONE_QUANTITY;

    man->mmu.area = ( zone_t* ) calloc( MIN_ZONE_QUANTITY, sizeof( zone_t ) );
    checki( man->mmu.area, "Error: can't allocate space for mmu." );

    if ( init_new_zone( &man->mmu ) != Success_Legend )
        return Error_leg;

    man->variables = ( variable_man_t* ) calloc( 4, sizeof( variable_man_t ) );
    man->var_size = 4;
    man->var_count = 0;

    was_init = true;
    return Success_Legend;
}


node_t*
find_space_node_t ( legend_man_t* man )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );

    mmu_man_t* mmu = &man->mmu;

    if ( mmu->area[ mmu->quantity - 1 ].quantity >= ZONE_SIZE )
        if ( init_new_zone( mmu ) == Error_leg )
            return nullptr;

    return (node_t *)(void *)(mmu->area[ mmu->quantity - 1 ].data_zone + sizeof( node_t ) * ( mmu->area[ mmu->quantity - 1 ].quantity++ ));
}


Errors_legend
destr_mmu ( legend_man_t* man )
{
    assert( man );

    for ( size_t i = 0; i < man->mmu.quantity; i++ )
        free( man->mmu.area[ i ].data_zone );

    free( man->mmu.area );

    man->mmu = {};
    return Success_Legend;
}


