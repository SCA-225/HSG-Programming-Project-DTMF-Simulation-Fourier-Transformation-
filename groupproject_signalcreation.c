//Titel: Frequency Detection trough fourier transformation (Signal Creation Part)
//Author: Samuel Andresen

//Description: This programm converts numbers into a signal and then read out the numbers from the signal trough a fourier transformation. This functionality should represent the DTMF functionality of older phones. 


#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>

// Converts a number from 0 to 9 into the Frequency according to DTMF
// Function works with only one input at a time to ensure reusability
void i_to_frequency_conversion(int input, int output[2]) {
    if (input == 1) { output[0] = 697; output[1] = 1209; }
    else if (input == 2) { output[0] = 697; output[1] = 1336; }
    else if (input == 3) { output[0] = 697; output[1] = 1477; }
    else if (input == 4) { output[0] = 770; output[1] = 1209; }
    else if (input == 5) { output[0] = 770; output[1] = 1336; }
    else if (input == 6) { output[0] = 770; output[1] = 1477; }
    else if (input == 7) { output[0] = 852; output[1] = 1209; }
    else if (input == 8) { output[0] = 852; output[1] = 1336; }
    else if (input == 9) { output[0] = 852; output[1] = 1477; }
    else if (input == 0) { output[0] = 941; output[1] = 1336; }
}

// Creation of a signal from two frequencies overlapping in one signal
void frequency_to_signal(int input[2], int isignalfrequenzy, double output[5000]){
    for(int i = 0; i < 5000; i++) {

        output[i] = sin(2*M_PI*input[0]*((double)i/isignalfrequenzy)) + sin(2*M_PI*input[1]*((double)i/isignalfrequenzy));

    }

}

int iinput[5];
int iinput_frequencies[5][2];
double fsignal[5][5000];
double dcomplete_signal[50000];
int idx = 0;
int j = 0;
int isignalduration = 5000; //in ms
int isignalfrequenzy = 50000; // in Hz

int main(){

    // Input of the initial numbers
    for (int i = 0; i < 5; i++){
        printf("\nInput your %i number (0-9):\n", i+1);
        scanf("%i", &iinput[i]);

        while(!j){

            if (iinput[i] < 0 || iinput[i] > 9){

                printf("Your Input is incorrect, please try again:\n");
                scanf("%i", &iinput[i]);

            } else {

                j = 1;
                printf("Input correct!\n");

            }
        }

        j = 0;

    }

    // Convert Inputs to frequencies
    for (int i = 0; i < 5; i++){

    i_to_frequency_conversion(iinput[i], iinput_frequencies[i]);

    }

    // Create the signal individual frequencies
    for (int i = 0; i < 5; i++){

    frequency_to_signal(iinput_frequencies[i], isignalfrequenzy, fsignal[i]);

    }

    // Create the complete signal
    for(int k = 0; k < 5; k++) {

        for(int n = 0; n < 5000; n++) {
        dcomplete_signal[idx++] = fsignal[k][n];
        }

        for(int n = 0; n < 5000; n++) {
        dcomplete_signal[idx++] = 0.0;
        }
    }

    // Save the signal in a csv for further analysis
    FILE *f = fopen("signal.csv", "w");
    if (f) {
    for (int i = 0; i < 50000; i++) {
        fprintf(f, "%f\n", dcomplete_signal[i]);
    }
    fclose(f);
    }





    return 0;
}