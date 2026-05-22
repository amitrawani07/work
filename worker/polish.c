#include <stdio.h>
#include <stdlib.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <time.h>

#define WORKERS 10
#define ITEMS 1000      // simulation length

// Uniform random
double uniform_random(double min, double max)
{
    return min + ((double)rand()/RAND_MAX)*(max-min);
}

// Normal random (Box-Muller)
double normal_random(double mean, double stddev)
{
    double u1 = ((double)rand()+1)/(RAND_MAX+1.0);
    double u2 = ((double)rand()+1)/(RAND_MAX+1.0);

    double z =
        sqrt(-2*log(u1)) *
        cos(2*M_PI*u2);

    return mean + stddev*z;
}

// Polishing time (reject <5)
double polishing_time()
{
    double t;

    do{
        t = normal_random(20,7);
    }while(t < 5);

    return t;
}

// Simulation
void simulate(int machines)
{
    double workerTime[WORKERS];
    double machineTime[10];

    double totalWait = 0;

    for(int i=0;i<WORKERS;i++)
        workerTime[i]=0;

    for(int i=0;i<machines;i++)
        machineTime[i]=0;

    for(int item=0; item<ITEMS; item++)
    {
        for(int w=0; w<WORKERS; w++)
        {
            // Assembly
            double assembly =
                uniform_random(100,300);

            workerTime[w]+=assembly;

            // Find earliest free machine
            int best=0;

            for(int m=1;m<machines;m++)
            {
                if(machineTime[m]
                   < machineTime[best])
                    best=m;
            }

            // Wait if needed
            double start =
                fmax(workerTime[w],
                     machineTime[best]);

            double wait =
                start-workerTime[w];

            totalWait+=wait;

            // Polishing
            machineTime[best] =
                start+polishing_time();

            // Worker free after polishing
            workerTime[w] =
                machineTime[best];
        }
    }

    printf("\nMachines = %d",machines);
    printf("\nAverage waiting = %.2f sec\n",
           totalWait/(ITEMS*WORKERS));
}

int main()
{
    srand(time(NULL));

    simulate(1);
    simulate(2);
    simulate(3);

    return 0;
}