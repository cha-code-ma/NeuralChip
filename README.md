# NeuralChip

In this repository I will first build a working neural network in C.

Reasons:
- Expanding my expertise in C, and understanding (again) how memory leaks and wrong indexing can cause problems.
- Without any libraries, I can understand the real maths behind neural networks.
- Understanding the benefits of well-ordered code.
- Learning how to import CSVs into C code.

This neural network can be used on microcontrollers for certain decision-making tasks.

## Progress

- Neural network and backpropagation working — **DONE**
- Initialize ESP32, see how it works, and add a sensor (camera or distance sensor) — **FUTURE**
- Make some kind of simulation in C using SDL3 — **FUTURE**

## Neural network section

We are using a basic neural network where the input and output sizes can be chosen independently.

The hidden layers all have the same number of perceptrons, and the number of hidden layers can also be chosen.

For now the data needs to be full; meaning no missing values, all numerical. Maybe later there will be checks in place for missing values (NULL)

<img width="588" height="400" alt="image" src="https://github.com/user-attachments/assets/bc521efc-1f34-4ee6-b83a-f96ef10f506e" />


### Activation function

The last layer always uses the sigmoid activation function, so the answer lies between 0 and 1. The reason for this choice is to see the output as a probability. The target has to be normalized.

For all other layers you can choose the activation function. You can choose between ReLU and sigmoid.


## ESP32: microcontroller
Possible electronics that may be used:
- ESP32
- ESP32-CAM (camera)
- distance_sensor (sound-based)
- servomotor

## Simulation / Game
Since the whole neural network is coded in C and shaders / 3D projection has been an instrest of mine, I will try to 

## Build / Run
This is an explanation for linux users.

-Download python3.


- To initialize add a .csv file to the input of a neural network:

    First add your `file.csv` to the `../neuralchip/source` map and run this command in your terminal:

    `python3 gen_csv.py file.csv data.c`

    Then all your data is stored in `data.c`, which will be used by `main.c`

    Then go to `../neuralchip/` and type *make*

    All C files should be compiled, so then we can run the program: `./build/program`
