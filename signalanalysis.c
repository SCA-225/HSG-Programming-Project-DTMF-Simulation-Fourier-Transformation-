//Titel: Frequency Detection trough fourir transformation (Detection Part)
//Author: Samuel Andresen

//Description: This programm analyzes the signal created before from the signal.csv file. The challenge is to detect the two frequencies that together formed the whole signal to decode which were the initial inputs.


#define _USE_MATH_DEFINES
#include <stdio.h>
#include <complex.h>
#include <math.h>


double dcomplete_signal[50000];
double dsignals[5][5000];
int idx = 0;
int N = 5000;
int fs = 50000;
int inputs[5];
int bw = 15; // Detection tolerance



int main(){

    // Open file and save content into variable
    FILE *f = fopen("signal.csv", "r");
        if (f) {
            for (int i = 0; i < 50000; i++) {
                fscanf(f, "%lf\n", &dcomplete_signal[i]);
            }
        fclose(f);
        }

    // split signal
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5000; j++) {
        
            dsignals[i][j] = dcomplete_signal[idx++];

        }
        idx = idx + 5000;
    }

    // Fourier Transformation (Inspiration from QuantitativeBytes on YT)
    // Most fft libaries had issues with the arm64 architecture so I had to do the transformation manually
    int K = N;
    double complex dft_output[5][5000];

    for (int i = 0; i < 5; i++){
    for (int k = 0; k<K; k++){

        double complex sum = 0.0 + 0.0*I;

        for (int n = 0; n<N; n++) {

            double realPart = cos(((2*M_PI)/N) * k * n);
            double imagPart = sin(((2*M_PI)/N) * k * n);

            double complex w = CMPLX(realPart, -imagPart);
            sum += dsignals[i][n] * w;

        }

        dft_output[i][k] = sum;


    }
}


    // Find peaks (Only the highest 2 peaks are relevant in the DTMF Signals)
    int freq[5][2];

    for (int j = 0; j < 5; j++){
        double highest_peak = cabs(dft_output[j][0]);
        int iindex_highest_peak = 0;

        for (int i = 0; i<5000/2; i++) {

            if (highest_peak < cabs(dft_output[j][i])){

            highest_peak = cabs(dft_output[j][i]);
            iindex_highest_peak = i;

            }

        }

        dft_output[j][iindex_highest_peak] = 0;

        double highest_peak2 = cabs(dft_output[j][0]);
        int iindex_highest_peak2 = 0;

        for (int i = 0; i<5000/2; i++) {

            if (highest_peak2 < cabs(dft_output[j][i])){

                highest_peak2 = cabs(dft_output[j][i]);
                iindex_highest_peak2 = i;

            }

        }

    

    freq[j][0] = iindex_highest_peak * fs / N;
    freq[j][1] = iindex_highest_peak2 * fs / N;

    if (freq[j][0] > freq[j][1]){
        int quicksave = freq[j][0];
        freq[j][0] = freq[j][1];
        freq[j][1] = quicksave;
    }

    printf("%i and %i\n",freq[j][0], freq[j][1]);

    }


printf("Your Inputs were:");

    for (int i = 0; i < 5; i++){

        int low  = freq[i][0];
        int high = freq[i][1];

        if ( (low  >= 697 - bw && low  <= 697 + bw) &&
         (high >= 1209 - bw && high <= 1209 + bw) )
        inputs[i] = 1;

    else if ( (low  >= 697 - bw && low  <= 697 + bw) &&
              (high >= 1336 - bw && high <= 1336 + bw) )
        inputs[i] = 2;

    else if ( (low  >= 697 - bw && low  <= 697 + bw) &&
              (high >= 1477 - bw && high <= 1477 + bw) )
        inputs[i] = 3;

    else if ( (low  >= 770 - bw && low  <= 770 + bw) &&
              (high >= 1209 - bw && high <= 1209 + bw) )
        inputs[i] = 4;

    else if ( (low  >= 770 - bw && low  <= 770 + bw) &&
              (high >= 1336 - bw && high <= 1336 + bw) )
        inputs[i] = 5;

    else if ( (low  >= 770 - bw && low  <= 770 + bw) &&
              (high >= 1477 - bw && high <= 1477 + bw) )
        inputs[i] = 6;

    else if ( (low  >= 852 - bw && low  <= 852 + bw) &&
              (high >= 1209 - bw && high <= 1209 + bw) )
        inputs[i] = 7;

    else if ( (low  >= 852 - bw && low  <= 852 + bw) &&
              (high >= 1336 - bw && high <= 1336 + bw) )
        inputs[i] = 8;

    else if ( (low  >= 852 - bw && low  <= 852 + bw) &&
              (high >= 1477 - bw && high <= 1477 + bw) )
        inputs[i] = 9;

    else if ( (low  >= 941 - bw && low  <= 941 + bw) &&
              (high >= 1336 - bw && high <= 1336 + bw) )
        inputs[i] = 0;

    else
        inputs[i] = -1;

        if (inputs[i] != -1){

        printf("%i", inputs[i]);

        } else printf("An Error occured!");


    }
printf("\n");




}