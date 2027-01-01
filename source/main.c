#include <stdio.h>
#include <stdlib.h>
#include "structs_enums.h"
#include "new_neural_network.h"
#include <string.h>
#include "matrix.h"
#include <time.h>
#include "vector.h"
#include "data.c"
int main(void) {
    //(unsigned int)time(NULL))
    srand(42);
    printf("start program\n");
    //==========================================
    //you can change these variables:
    bool classification = true;
    int number_hidden_layers = 2;
    int hidden_layers_width = 8;
    float learning_rate = 0.01f;
    int repeating_repititions = 1000;
    bool global_normalisation = true;
    float devisor_normalisation = 1.0f;
    int show_rows_print = 5;

    //=========================================

    int width_tabel_print = max_string_length(kolomnamen, kolom_count);
    int output_size = 1; //amount of targets
    int input_size = kolom_count-1; //with one target (amount of features)
    matrix *matrix_features;
    //SET ALL DATA INTO MATRIX!
    matrix *matrix_data = new_matrix((int)data_count, (int)kolom_count); if(!matrix_data) return 1;

    for (size_t i = 0; i < data_count; i++) {
        for (size_t j = 0; j < kolom_count; j++) {

            matrix_data->value[i][j] = strtof(data[i].fields[j], NULL);
        }
    }

    float **max_min = matrix_normalize_features(matrix_data, false, 100.0f, matrix_data->column_length, max_min);

    matrix_features = matrix_slice_column(matrix_data, 0, matrix_data->column_length-1);
    if (!matrix_features) return 1;
    //============================================
    char **features_names = malloc(sizeof(char *)* kolom_count - output_size); if(!features_names) return 1;
    char **target_names =  malloc(sizeof(char *)* output_size); if(!target_names) return 1;
    int ti = 0;
    for (int i = 0; i < (int)kolom_count; i++) {
        if (i >= input_size) {
            target_names[ti] = malloc(sizeof(char) *strlen(kolomnamen[ti])); if(!target_names[ti]) return 1;
            strcpy(target_names[ti],kolomnamen[ti+ input_size] );
            ti++;
            continue;
        }
        features_names[i] = malloc(sizeof(char) *strlen(kolomnamen[i])); if(!features_names[i]) return 1;
        strcpy(features_names[i],kolomnamen[i] );
    }



    //========================================
    //HERE COMES UR DATA (features): each row is a sample.




    //matrix *features_targets = matrix_init(2, 4, d_sample_1, d_sample_2); if(!features_targets) return 1;
    //matrix_normalize_features(features, global_normalisation, devisor_normalisation, features->column_length);
    //matrix_normalize_features(features_targets, global_normalisation, devisor_normalisation, features->column_length);

    neural *network = neural_init(number_hidden_layers, input_size,
                                output_size, hidden_layers_width, learning_rate,
                                features_names, target_names, ACT_ReLU);

    //=================
        //TEST
        //matrix_print(matrix_data);

    //============
    printf("\nBEFORE TRAINING\n");
    print_loss(network, matrix_data, show_rows_print);
    train(network, matrix_data, repeating_repititions);
    printf("\nAFTER TRAINING\n");
    print_loss(network, matrix_data, show_rows_print);
    neural_guess(network, matrix_features, show_rows_print, width_tabel_print, max_min);
    return 0;
}