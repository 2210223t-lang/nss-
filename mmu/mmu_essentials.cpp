#include <assert.h>
#include <stdio.h>

#include "../legend_config.h"
#include "../debug/log.h"
#include "mmu.h"



node*
NewNode ( legend_man* man, int type, node_data data, node* left, node* right )
{
    assert( man );

    node* result = ( node* ) find_space_node( man );
    if ( !result )
        return nullptr;

    result->left = left;
    result->right = right;
    result->type = type;
    result->data = data; //TODO add checks for data consistency

    printlg( "Successfully allocated memory for node.\n\n" );
    return result;
}
