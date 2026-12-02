// Usage: ./TestCustomFunctions [path/to/MysteryDataXXXXX.txt]
// Starting parameters are estimated from the data (mean, median, spread). 
// Edit the "PARAMETERS TO TUNE" block in main() to vary them
//see Outputs/png/<name>_fit.png
//see also Outputs/png/<name>_sampled.png.

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <filesystem>
#include "CustomFunctions.h"


const int NDIV_INTEGRAL = 100000; //Simpson sub-intervals for the normalisation integral
const int NBINS = 100;            //Histogram bins for the data and sampled points
const int NSAMPLES = 100000;      //Number of Metropolis samples to generate

//Read one number each line
std::vector<double> readData(const std::string &filename){
  std::vector<double> data;
  std::ifstream file(filename);
  if (!file){
    std::cout << "Could not open " << filename << std::endl;
    return data;
  }

  double value;
  while (file >> value) data.push_back(value);
  return data;
}

//Finding data
std::string findMysteryFile(){
  const std::string dir = "Outputs/data";
  if (!std::filesystem::exists(dir)) return "";
  for (const auto &entry : std::filesystem::directory_iterator(dir)){
    std::string name = entry.path().filename().string();
    if (name.rfind("MysteryData", 0) == 0 && entry.path().extension() == ".txt")
      return entry.path().string();
  }

  return "";
}


//Fill in the function curve and the data histogram, and print the function information
void prepare(FiniteFunction &f, std::vector<double> &data){
  f.integral(NDIV_INTEGRAL);
  f.printInfo();
  f.plotFunction();
  f.plotData(data, NBINS, true);
}

//Try several proposal widths, report the acceptance rate for each, and return the width with acceptance rate is closest to ~44% 
double chooseProposalWidth(FiniteFunction &f, double dataSD){
  std::cout << "Proposal width scan (width in units of the data standard deviation):" << std::endl;
  const double factors[] = {0.01, 0.05, 0.1, 0.25, 0.5, 1.0, 2.0, 5.0};
  double bestSigma = dataSD;
  double bestDiff = 1e9;
  for (double factor : factors){
    double sigma = factor*dataSD;
    f.sampleMetropolis(20000, sigma);

    double rate = f.acceptanceRate();
    std::cout << "  sigma = " << sigma << " (" << factor << " x SD): acceptance = " << rate << std::endl;
    if (std::fabs(rate - 0.44) < bestDiff){
      bestDiff = std::fabs(rate - 0.44);
      bestSigma = sigma;
    }
  }

  std::cout << "Using proposal width " << bestSigma << std::endl;
  return bestSigma;
}

//Run the full test for one function type

template <typename F, typename... Args>
void runFunction(const std::string &name, double rangeMin, double rangeMax,
                 std::vector<double> &data, double dataSD, Args... params){
  std::cout << "\n=============== " << name << " ===============" << std::endl;
  {
    F fit(rangeMin, rangeMax, name + "_fit", params...);
    prepare(fit, data);
  }
  {
    F sampled(rangeMin, rangeMax, name + "_sampled", params...);
    prepare(sampled, data);
    double sigma = chooseProposalWidth(sampled, dataSD);
    std::vector<double> samples = sampled.sampleMetropolis(NSAMPLES, sigma);
    std::cout << "Generated " << samples.size() << " samples, acceptance rate "
              << sampled.acceptanceRate() << std::endl;
    sampled.plotData(samples, NBINS, false);
  }

}

int main(int argc, char **argv){
  std::string filename = (argc > 1) ? argv[1] : findMysteryFile();
  if (filename.empty()){
    std::cout << "No data file given and none found in Outputs/data. Run ./GenerateRandomData first." << std::endl;
    return 1;
  }
  std::vector<double> data = readData(filename);
  if (data.size() < 4){
    std::cout << "Not enough data read from " << filename << std::endl;
    return 1;
  }
  std::cout << "Read " << data.size() << " points from " << filename << std::endl;

  //Basic statistics, used to give sensible starting parameters
  std::vector<double> sorted = data;
  std::sort(sorted.begin(), sorted.end());
  double dataMin = sorted.front();
  double dataMax = sorted.back();
  double mean = 0.0;
  for (double x : data) mean += x;
  mean /= data.size();
  double var = 0.0;
  for (double x : data) var += (x - mean)*(x - mean);
  double sd = std::sqrt(var/(data.size() - 1));
  double median = sorted[sorted.size()/2];
  double halfIQR = 0.5*(sorted[3*sorted.size()/4] - sorted[sorted.size()/4]); //Cauchy gamma = half the IQR
  std::cout << "Data: min " << dataMin << ", max " << dataMax << ", mean " << mean
            << ", sd " << sd << ", median " << median << std::endl;

  //Range of the functions: the data range, padded slightly
  double pad = 0.05*(dataMax - dataMin);
  double rangeMin = dataMin - pad;
  double rangeMax = dataMax + pad;

  // ===================== PARAMETERS TO TUNE =====================
  //Normal
  double normMu = mean;
  double normSigma = sd;
  //Cauchy-Lorentz (gamma > 0)
  double cauchyX0 = median;
  double cauchyGamma = halfIQR;
  //Crystal Ball (sigma > 0, alpha > 0, n > 1)
  double cbXbar = median;
  double cbSigma = halfIQR;
  double cbAlpha = 1.0;
  double cbN = 2.0;
  // ==============================================================

  runFunction<NormalFunction>("Normal", rangeMin, rangeMax, data, sd, normMu, normSigma);
  runFunction<CauchyLorentzFunction>("CauchyLorentz", rangeMin, rangeMax, data, sd, cauchyX0, cauchyGamma);
  runFunction<CrystalBallFunction>("CrystalBall", rangeMin, rangeMax, data, sd, cbXbar, cbSigma, cbAlpha, cbN);

  return 0;
}