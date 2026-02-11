#include "custom_hash.h"
#include <stdio.h>
#include <stdlib.h>
#include "bst.h"
#include <omp.h>

#define CUTOFF 8


hash_t tree_hash_seq(node_t *root){
    if (root == NULL) {
        return hash_empty();
    }
    //printf("%d\n", root->key);
    hash_t left_hash = tree_hash_seq(root->left);
    hash_t right_hash = tree_hash_seq(root->right);

    return hash_combine(left_hash, root->key, right_hash);
}

hash_t tree_hash_parallel(node_t *root, int depth) {
    
    if (root == NULL){

        return hash_empty();
    }

    //cutoff
    if (depth <= 0){
        return tree_hash_seq(root);
    }

    hash_t left_hash, right_hash;

    #pragma omp task shared(left_hash)
    {
        left_hash = tree_hash_parallel(root->left, depth - 1);
    }
    
    #pragma omp task shared(right_hash)
    {
        right_hash = tree_hash_parallel(root->right,depth - 1);
    }
    
    #pragma omp taskwait

    return hash_combine(left_hash, root->key, right_hash);
}

float calculate_sequential(node_t *root, hash_t *hash_value) {
    double start, end;

    start = omp_get_wtime();
    
    *hash_value = tree_hash_seq(root);
    end = omp_get_wtime();

    return (float)(end - start);
}

float calculate_parallel(node_t *root, hash_t *hash_value,int cutoff) {
    double start, end;

    start = omp_get_wtime();

    #pragma omp parallel
    {
        #pragma omp single
        {
            *hash_value = tree_hash_parallel(root, cutoff);
        }
    }
  
    end = omp_get_wtime();

    return (float) (end - start);
}

int main(int argc, char *argv[]) 
{

    int seed = atoi(argv[1]);
    int number_of_nodes = atoi(argv[2]);

    node_t *root = generate_tree(seed, number_of_nodes);

    //printf("nodes:%d", number_of_nodes);
    hash_t seq_hash, par_hash;
    
    float seq_time = calculate_sequential(root, &seq_hash);
    

    float par_time = calculate_parallel(root, &par_hash,CUTOFF); 


    printf("0x%016lx\n", par_hash);
    printf("%.6f\n", seq_time);
    printf("%.6f\n", par_time);

    free_tree(root);

    return 0;
}