# SUPAC++ Labs 3 and 4

## Build
make                  # builds TestFiniteFunctions and TestCustomFunctions

Adjust INCLUDES in the Makefile if gnuplot-iostream.h is not at ../../GNUplot/.

## Run
./GenerateRandomData                       # creates Output/Data/MysteryDataXXXXX.txt
./TestFiniteFunctions [datafile]           # default 1/(1+x^2) vs data -> Outputs/png/DefaultFunction.png
./TestCustomFunctions [datafile]           # Normal, Cauchy-Lorentz, Crystal Ball

If no data file is given, the first Output/Data/MysteryData*.txt is used.

## Files
- FiniteFunctions.h/.cxx: base class. Added a Simpson's-rule `integrate`, and `sampleMetropolis(Nsamples, sigma, burnIn)` which works for any subclass via the virtual `callFunction`.
- CustomFunctions.h/.cxx: NormalFunction, CauchyLorentzFunction, CrystalBallFunction.
- TestCustomFunctions.cxx: starting parameters come from the data; edit the "PARAMETERS TO TUNE" block in main() to vary them. It also scans proposal widths for the Metropolis sampler and uses the one with acceptance closest to 44%.
- Plots: Outputs/png/<Name>_fit.png (function + data), Outputs/png/<Name>_sampled.png (function + data + samples).