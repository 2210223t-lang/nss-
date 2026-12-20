#include <assert.h>
#include <stdio.h>

#include "legend_config.h"
#include "log.h"
#include "mmu.h"



node_t*
Newnode ( legend_man_t* man, int type, node_data_t data, node_t* left, node_t* right )
{
    if ( !man || man->stat != Success_Legend )
        return nullptr;

    assert( man );

    node_t* result = ( node_t* ) find_space_node_t( man );
    if ( !result )
        return nullptr;

    result->left = left;
    result->right = right;
    result->type = type;
    result->data = data; //TODO add checks for data consistency

    printlg( "Successfully allocated memory for node_t.\n\n" );
    return result;
}



// node_t*
// get_node_t ( legend_man_t* man, size_t num )
// {
//     assert( man );
//
//     if ( num > man->mmu.area[ man->mmu.quantity - 1 ] )
//
//
// }


