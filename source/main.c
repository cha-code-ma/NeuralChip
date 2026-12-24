#include <stdio.h>
#include "structs_enums.h"
#include "neural_network.h"
#include <string.h>
#include "matrix.h"
#include <time.h>


int main(void) {
    srand((unsigned int)time(NULL));
    printf("start program\n");
    //==========================================
    //you can change these variables:
    int input_size = 2;
    int output_size = 2;
    int number_hidden_layers = 3;
    int hidden_layers_width = 2;
    float learning_rate = 0.1f;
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
    //HERE COMES UR DATA (features): each column is one feature, each row is a sample.
    float *sample_1 = malloc(sizeof(float) * input_size);
    sample_1[0] = 40;
    sample_1[1] = 10;
    float *sample_2 = malloc(sizeof(float) * input_size);
    sample_2[0] = 10;
    sample_2[1] = 30;
    printf("data is set\n");
    matrix *features = matrix_init(2, 2, sample_1, sample_2); if(!features) return 1;

    printf("start_real_part\n");

    neural *network = neural_init(number_hidden_layers, input_size,
                                output_size, hidden_layers_width, learning_rate,
                                features_names, targets_names);

    printf("neural network initialised\n");
    neural_guess(network, features);

    printf("network done\n");


    return 0;
}