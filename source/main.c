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
    int input_size = column_count-1; //with one target (amount of features)
    int output_size = 1; //amount of targets
    int number_hidden_layers = 5;
    int hidden_layers_width = 10;
    float learning_rate = 0.01f;
    int repeating_repititions = 5;
    bool global_normalisation = true;
    float devisor_normalisation = 1.0f;
    int show_rows = 5;
    //=========================================
    matrix *matrix_features;
    matrix *matrix_data = new_matrix((int)data_count, (int)column_count); if(!matrix_data) return 1;

    for (size_t i = 0; i < data_count; i++) {
        const char *columns[]  =
        {data[i].age, data[i].sex, data[i].bmi, data[i].bp,
        data[i].s1, data[i].s2, data[i].s3, data[i].s4, data[i].s5, data[i].s6, data[i].target}; //make self

        for (size_t j = 0; j < column_count; j++) {
            matrix_data->value[i][j] = strtof(columns[j], NULL);
        }
    }
    float *max_min = matrix_normalize_features(matrix_data, false, 100.0f, matrix_data->column_length);
    matrix_features = matrix_slice_column(matrix_data, 0, matrix_data->column_length-1);
    if (!matrix_features) return 1;
    //============================================
    char **features_names = malloc(sizeof(char *)* column_count - output_size); if(!features_names) return 1;
    char **target_names =  malloc(sizeof(char *)* output_size); if(!target_names) return 1;
    for (int i = 0; i < (int)column_count; i++) {
        if (i > input_size) {
            target_names[i] = malloc(sizeof(char) *strlen(kolomnamen[i])); if(!target_names[i]) return 1;
            strcpy(target_names[i],kolomnamen[i] );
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

    print_loss(network, matrix_data, show_rows);
    train(network, matrix_data, repeating_repititions);
    print_loss(network, matrix_data, show_rows);
    neural_guess(network, matrix_features, show_rows);
    return 0;
}