#include <stdio.h>
#include "structs_enums.h"
#include "new_neural_network.h"
#include <string.h>
#include "matrix.h"
#include <time.h>
#include "vector.h"

int main(void) {
    //(unsigned int)time(NULL))
    srand(42);
    printf("start program\n");
    //==========================================
    //you can change these variables:
    int input_size = 2;
    int output_size = 2;
    int number_hidden_layers = 1;
    int hidden_layers_width = 2;
    float learning_rate = 0.5f;
    int repeating_repititions = 2;
    bool global_normalisation = true;
    float devisor_normalisation = 1.0f;
    //=========================================


    char **features_names = malloc(sizeof(char *)* input_size); if(!features_names) return 1;
    for (int i = 0; i < input_size; i++) {
        features_names[i] = malloc(sizeof(char) * 16); if(!features_names[i]) return 1;
    }
    char **targets_names = malloc(sizeof(char *)* output_size); if(!targets_names) return 1;
    for (int i = 0; i < output_size; i++) {
        targets_names[i] = malloc(sizeof(char) * 16); if(!targets_names[i]) return 1;
    }
    printf("names are malloced\n");
    //==========================================
    //set the names manually here for features: (strcpy(feature_names[k], "TEXT")), max 15 letters
    strcpy(features_names[0], "price");
    strcpy(features_names[1], "area");



    //set the names manually here of targets: (strcpy(targets_names[k], "TEXT")), max 15 letters
    strcpy(targets_names[0], "big_home" );
    strcpy(targets_names[1], "small_home");

    //========================================
    //HERE COMES UR DATA (features): each row is a sample.
    float *sample_1 = malloc(sizeof(float) * input_size);
    sample_1[0] = 70.5f;
    sample_1[1] = 10;
    float *sample_2 = malloc(sizeof(float) * input_size);
    sample_2[0] = 10;
    sample_2[1] = 30;

    printf("sample_1 ptr = %p, sample_1[0] = %f\n", (void*)sample_1, sample_1[0]);
    printf("sample_2 ptr = %p, sample_2[0] = %f\n", (void*)sample_2, sample_2[0]);
    matrix *features = matrix_init(2, 2, sample_1, sample_2);
    printf("features->value[0] ptr = %p\n", (void*)features->value[0]);
    printf("features->value[1] ptr = %p\n", (void*)features->value[1]);
    printf("features->value[0][0] = %f\n", features->value[0][0]);
    printf("features na init:\n");
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            printf("%f ", features->value[i][j]);
        }
        printf("\n");
    }
    float *d_sample_1 = malloc(sizeof(float) * (input_size+output_size));
    d_sample_1[0] = sample_1[0];
    d_sample_1[1] = sample_1[1];
    d_sample_1[2] = 0.9f;
    d_sample_1[3] = 0.1f;
    float *d_sample_2 = malloc(sizeof(float) * (input_size+output_size));
    d_sample_2[0] = sample_2[0];
    d_sample_2[1] = sample_2[1];
    d_sample_2[2] = 0.1f;
    d_sample_2[3] = 0.9f;

    matrix *features_targets = matrix_init(2, 4, d_sample_1, d_sample_2); if(!features_targets) return 1;
    matrix_normalize_features(features, global_normalisation, devisor_normalisation, features->column_length);
    matrix_normalize_features(features_targets, global_normalisation, devisor_normalisation, features->column_length);

    neural *network = neural_init(number_hidden_layers, input_size,
                                output_size, hidden_layers_width, learning_rate,
                                features_names, targets_names, ACT_ReLU);

    //=================
        //TEST


    //============



    neural_guess(network, features);

    train(network, features_targets, repeating_repititions);

    neural_guess(network, features);
    return 0;
}

